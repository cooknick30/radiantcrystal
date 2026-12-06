#include <mgba/core/core.h>
#include <mgba/core/serialize.h>
#include <mgba/core/interface.h>
#include <mgba-util/vfs.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <time.h>

#include <mgba/core/log.h>
static void nolog(struct mLogger* l,int c,enum mLogLevel lv,const char* f,va_list a){(void)l;(void)c;(void)lv;(void)f;(void)a;}
static struct mLogger nl={.log=nolog};
static struct mCore* core;
static long long baseTime = 0; static unsigned long long frames = 0;
static void rtcSample(struct mRTCSource* s){(void)s;}
static time_t rtcTime(struct mRTCSource* s){(void)s; return (time_t)(baseTime + frames/60);}
static struct mRTCSource rtc = { rtcSample, rtcTime, NULL, NULL };

int main(int argc, char** argv){
  if(argc<3){fprintf(stderr,"usage: h rom save\n");return 1;}
  mLogSetDefaultLogger(&nl);
  core = mCoreFind(argv[1]);
  if(!core||!core->init(core)){fprintf(stderr,"core fail\n");return 1;}
  mCoreInitConfig(core,NULL);
  unsigned w,h; core->desiredVideoDimensions(core,&w,&h);
  color_t* buf = malloc(w*h*sizeof(color_t));
  core->setVideoBuffer(core,buf,w);
  if(!mCoreLoadFile(core,argv[1])){fprintf(stderr,"load fail\n");return 1;}
  struct VFile* sv = VFileOpen(argv[2], O_CREAT|O_RDWR);
  core->loadSave(core, sv);
  baseTime = time(NULL);
  mCoreSetRTC(core, &rtc);
  core->reset(core);
  char line[65536];
  setvbuf(stdout,NULL,_IOLBF,0);
  while(fgets(line,sizeof line,stdin)){
    char cmd[16]={0}; sscanf(line,"%15s",cmd);
    if(!strcmp(cmd,"f")){ unsigned n=0,k=0; sscanf(line+1,"%u %x",&n,&k);
      core->setKeys(core,k); for(unsigned i=0;i<n;i++){core->runFrame(core);frames++;} core->setKeys(core,0); printf("ok\n");}
    else if(!strcmp(cmd,"r")){ unsigned a,l; sscanf(line+1,"%x %u",&a,&l);
      for(unsigned i=0;i<l;i++) printf("%02x",core->busRead8(core,a+i)); printf("\n");}
    else if(!strcmp(cmd,"w")){ unsigned a; char hex[65000]; sscanf(line+1,"%x %64999s",&a,hex);
      for(size_t i=0;hex[2*i]&&hex[2*i+1];i++){unsigned b; sscanf(hex+2*i,"%2x",&b); core->busWrite8(core,a+i,b);} printf("ok\n");}
    else if(!strcmp(cmd,"shot")){ char p[512]; sscanf(line+4,"%511s",p); FILE* fp=fopen(p,"wb");
      fprintf(fp,"P6\n%u %u\n255\n",w,h); for(unsigned i=0;i<w*h;i++){uint32_t c=buf[i]; unsigned char px[3]={c&0xff,(c>>8)&0xff,(c>>16)&0xff}; fwrite(px,1,3,fp);} fclose(fp); printf("ok\n");}
    else if(!strcmp(cmd,"ss")){ char p[512]; sscanf(line+2,"%511s",p); struct VFile* vf=VFileOpen(p,O_CREAT|O_TRUNC|O_RDWR); bool r=mCoreSaveStateNamed(core,vf,SAVESTATE_SAVEDATA|SAVESTATE_RTC); vf->close(vf); printf(r?"ok\n":"err\n");}
    else if(!strcmp(cmd,"ls")){ char p[512]; sscanf(line+2,"%511s",p); struct VFile* vf=VFileOpen(p,O_RDONLY); bool r=vf&&mCoreLoadStateNamed(core,vf,SAVESTATE_SAVEDATA|SAVESTATE_RTC); if(vf)vf->close(vf); printf(r?"ok\n":"err\n");}
    else if(!strcmp(cmd,"time")){ long long t; sscanf(line+4,"%lld",&t); baseTime=t-(long long)(frames/60); printf("ok\n");}
    else if(!strcmp(cmd,"q")) break;
    else printf("err unknown\n");
  }
  sv->close(sv);
  return 0;
}
