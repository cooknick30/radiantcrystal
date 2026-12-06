// hr.c: the same line protocol as h.c (see emu.py), served by a libretro core
// instead of libmgba. Used with VBA-M's core (vbam_libretro.so), the emulator
// Delta is built on, so the play-test scripts can run there unchanged.
//
//   gcc -O2 -o porting/playtest/hr porting/playtest/hr.c -ldl
//   EMU_HOST=hr VBAM_CORE=/path/vbam_libretro.so python3 porting/playtest/boot.py
//
// Commands: f N KEYS, r ADDR LEN, w ADDR HEX, shot PATH, ss PATH, ls PATH,
// time T (accepted, ignored: VBA-M's RTC follows the host clock), sync (write
// the save file now), q (write the save file and quit).
#include <dlfcn.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The few libretro definitions this host needs (libretro.h, MIT licensed API).
#define RETRO_ENVIRONMENT_GET_CAN_DUPE 3
#define RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY 9
#define RETRO_ENVIRONMENT_SET_PIXEL_FORMAT 10
#define RETRO_ENVIRONMENT_GET_VARIABLE 15
#define RETRO_ENVIRONMENT_GET_LOG_INTERFACE 27
#define RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY 31
#define RETRO_ENVIRONMENT_SET_MEMORY_MAPS (36 | 0x10000)
#define RETRO_PIXEL_FORMAT_XRGB8888 1
#define RETRO_MEMORY_SAVE_RAM 0
#define RETRO_DEVICE_JOYPAD 1

struct retro_game_info { const char *path; const void *data; size_t size; const char *meta; };
struct retro_variable { const char *key; const char *value; };
struct retro_memory_descriptor {
    uint64_t flags; void *ptr; size_t offset, start, select, disconnect, len; const char *addrspace;
};
struct retro_memory_map { const struct retro_memory_descriptor *descriptors; unsigned num_descriptors; };

typedef bool (*env_t)(unsigned, void *);
struct retro_log_callback { void (*log)(int level, const char *fmt, ...); };
static void nolog(int level, const char *fmt, ...) { (void)level; (void)fmt; }
static void (*r_init)(void), (*r_run)(void), (*r_set_port)(unsigned, unsigned);
static void (*r_set_env)(env_t), (*r_set_video)(void *), (*r_set_audio)(void *),
    (*r_set_audio_batch)(void *), (*r_set_input_poll)(void *), (*r_set_input_state)(void *);
static bool (*r_load_game)(const struct retro_game_info *);
static void *(*r_mem_data)(unsigned);
static size_t (*r_mem_size)(unsigned), (*r_ser_size)(void);
static bool (*r_serialize)(void *, size_t), (*r_unserialize)(const void *, size_t);

static struct retro_memory_descriptor sMap[32];
static unsigned sMapCount;
static uint32_t sFrame[240 * 160];
static int sFormat;
static unsigned sKeys; // GBA KEYINPUT bit order, as emu.py sends it

static bool env(unsigned cmd, void *data)
{
    switch (cmd) {
    case RETRO_ENVIRONMENT_GET_LOG_INTERFACE: ((struct retro_log_callback *)data)->log = nolog; return true;
    case RETRO_ENVIRONMENT_GET_CAN_DUPE: *(bool *)data = true; return true;
    case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY:
    case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY: *(const char **)data = "."; return true;
    case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT:
        sFormat = *(int *)data; // 0 = 0RGB1555, 1 = XRGB8888, 2 = RGB565
        return true;
    case RETRO_ENVIRONMENT_GET_VARIABLE: ((struct retro_variable *)data)->value = NULL; return false;
    case RETRO_ENVIRONMENT_SET_MEMORY_MAPS: {
        const struct retro_memory_map *m = data;
        sMapCount = m->num_descriptors < 32 ? m->num_descriptors : 32;
        memcpy(sMap, m->descriptors, sMapCount * sizeof(sMap[0]));
        return true;
    }
    }
    return false;
}

static void video(const void *data, unsigned w, unsigned h, size_t pitch)
{
    if (!data || w > 240 || h > 160) return;
    for (unsigned y = 0; y < h; y++) {
        const uint8_t *row = (const uint8_t *)data + y * pitch;
        for (unsigned x = 0; x < w; x++) {
            uint32_t c;
            if (sFormat == 1) {
                c = ((const uint32_t *)row)[x];
            } else {
                unsigned p = ((const uint16_t *)row)[x], r, g, b;
                if (sFormat == 2) { r = p >> 11; g = (p >> 5) & 63; b = p & 31; g = g * 255 / 63; }
                else { r = (p >> 10) & 31; g = (p >> 5) & 31; b = p & 31; g = g * 255 / 31; }
                c = (r * 255 / 31) << 16 | g << 8 | b * 255 / 31;
            }
            sFrame[y * 240 + x] = c;
        }
    }
}
static void audio(int16_t l, int16_t r) { (void)l; (void)r; }
static size_t audio_batch(const int16_t *d, size_t n) { (void)d; return n; }
static void input_poll(void) {}
static int16_t input_state(unsigned port, unsigned device, unsigned index, unsigned id)
{
    // libretro joypad ids -> GBA key bits (A B Select Start Right Left Up Down R L)
    static const int bit[16] = {1, -1, 2, 3, 6, 7, 5, 4, 0, -1, 9, 8, -1, -1, -1, -1};
    (void)index;
    if (port || device != RETRO_DEVICE_JOYPAD || id >= 16 || bit[id] < 0) return 0;
    return (sKeys >> bit[id]) & 1;
}

static uint8_t *bus(uint32_t a)
{
    for (unsigned i = 0; i < sMapCount; i++) {
        const struct retro_memory_descriptor *d = &sMap[i];
        if (!d->ptr || !d->len) continue;
        if (d->select ? (a & d->select) == (d->start & d->select) : (a >= d->start && a < d->start + d->len))
            return (uint8_t *)d->ptr + d->offset + (a - d->start) % d->len;
    }
    return NULL;
}

static void *readfile(const char *p, size_t *n)
{
    FILE *f = fopen(p, "rb"); void *b;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END); *n = ftell(f); fseek(f, 0, SEEK_SET);
    b = malloc(*n ? *n : 1);
    if (fread(b, 1, *n, f) != *n) { free(b); b = NULL; }
    fclose(f);
    return b;
}

static void writesave(const char *p)
{
    void *s = r_mem_data(RETRO_MEMORY_SAVE_RAM); size_t n = r_mem_size(RETRO_MEMORY_SAVE_RAM);
    FILE *f;
    if (!s || !n || !(f = fopen(p, "wb"))) return;
    fwrite(s, 1, n, f);
    fclose(f);
}

#define SYM(v, name) if (!(*(void **)&v = dlsym(lib, name))) { fprintf(stderr, "missing %s\n", name); return 1; }

int main(int argc, char **argv)
{
    const char *core = getenv("VBAM_CORE");
    void *lib, *rom, *sav;
    size_t romSize, savSize;
    char line[65536];

    if (argc < 3) { fprintf(stderr, "usage: VBAM_CORE=core.so hr rom save\n"); return 1; }
    if (!(lib = dlopen(core ? core : "./vbam_libretro.so", RTLD_NOW))) { fprintf(stderr, "%s\n", dlerror()); return 1; }
    SYM(r_init, "retro_init") SYM(r_set_port, "retro_set_controller_port_device") SYM(r_run, "retro_run") SYM(r_set_env, "retro_set_environment")
    SYM(r_set_video, "retro_set_video_refresh") SYM(r_set_audio, "retro_set_audio_sample")
    SYM(r_set_audio_batch, "retro_set_audio_sample_batch") SYM(r_set_input_poll, "retro_set_input_poll")
    SYM(r_set_input_state, "retro_set_input_state") SYM(r_load_game, "retro_load_game")
    SYM(r_mem_data, "retro_get_memory_data") SYM(r_mem_size, "retro_get_memory_size")
    SYM(r_ser_size, "retro_serialize_size") SYM(r_serialize, "retro_serialize") SYM(r_unserialize, "retro_unserialize")

    r_set_env(env);
    r_init();
    r_set_video((void *)video); r_set_audio((void *)audio); r_set_audio_batch((void *)audio_batch);
    r_set_input_poll((void *)input_poll); r_set_input_state((void *)input_state);
    if (!(rom = readfile(argv[1], &romSize))) { fprintf(stderr, "can't read %s\n", argv[1]); return 1; }
    struct retro_game_info gi = {argv[1], rom, romSize, NULL};
    if (!r_load_game(&gi)) { fprintf(stderr, "load fail\n"); return 1; }
    r_set_port(0, RETRO_DEVICE_JOYPAD);
    if ((sav = readfile(argv[2], &savSize))) {
        // mGBA appends 16 bytes of RTC state; VBA-M wants the bare flash image.
        size_t n = r_mem_size(RETRO_MEMORY_SAVE_RAM);
        void *s = r_mem_data(RETRO_MEMORY_SAVE_RAM);
        if (s) memcpy(s, sav, savSize < n ? savSize : n);
        free(sav);
    }

    setvbuf(stdout, NULL, _IOLBF, 0);
    while (fgets(line, sizeof line, stdin)) {
        char cmd[16] = {0};
        sscanf(line, "%15s", cmd);
        if (!strcmp(cmd, "f")) {
            unsigned n = 0, k = 0;
            sscanf(line + 1, "%u %x", &n, &k);
            sKeys = k;
            for (unsigned i = 0; i < n; i++) r_run();
            sKeys = 0;
            printf("ok\n");
        } else if (!strcmp(cmd, "r")) {
            unsigned a, l;
            sscanf(line + 1, "%x %u", &a, &l);
            for (unsigned i = 0; i < l; i++) { uint8_t *p = bus(a + i); printf("%02x", p ? *p : 0); }
            printf("\n");
        } else if (!strcmp(cmd, "w")) {
            unsigned a; static char hex[65000];
            sscanf(line + 1, "%x %64999s", &a, hex);
            for (size_t i = 0; hex[2 * i] && hex[2 * i + 1]; i++) {
                unsigned b; uint8_t *p = bus(a + i);
                sscanf(hex + 2 * i, "%2x", &b);
                if (p) *p = b;
            }
            printf("ok\n");
        } else if (!strcmp(cmd, "shot")) {
            char p[512]; FILE *fp;
            sscanf(line + 4, "%511s", p);
            if (!(fp = fopen(p, "wb"))) { printf("err\n"); continue; }
            fprintf(fp, "P6\n240 160\n255\n");
            for (unsigned i = 0; i < 240 * 160; i++) {
                uint32_t c = sFrame[i];
                unsigned char px[3] = {(c >> 16) & 0xff, (c >> 8) & 0xff, c & 0xff};
                fwrite(px, 1, 3, fp);
            }
            fclose(fp);
            printf("ok\n");
        } else if (!strcmp(cmd, "ss")) {
            char p[512]; size_t n = r_ser_size(); void *b = malloc(n); FILE *fp;
            sscanf(line + 2, "%511s", p);
            bool ok = r_serialize(b, n) && (fp = fopen(p, "wb")) && fwrite(b, 1, n, fp) == n;
            if (ok) fclose(fp);
            free(b);
            printf(ok ? "ok\n" : "err\n");
        } else if (!strcmp(cmd, "ls")) {
            char p[512]; size_t n; void *b;
            sscanf(line + 2, "%511s", p);
            b = readfile(p, &n);
            bool ok = b && r_unserialize(b, n);
            free(b);
            printf(ok ? "ok\n" : "err\n");
        } else if (!strcmp(cmd, "time")) {
            printf("ok\n");
        } else if (!strcmp(cmd, "sync")) {
            writesave(argv[2]);
            printf("ok\n");
        } else if (!strcmp(cmd, "q")) {
            break;
        } else {
            printf("err unknown\n");
        }
    }
    writesave(argv[2]);
    return 0;
}
