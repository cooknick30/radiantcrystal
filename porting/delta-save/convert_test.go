package main

import (
	"bytes"
	"os"
	"path/filepath"
	"testing"
)

func TestConvert(t *testing.T) {
	dir := t.TempDir()
	write := func(name string, n int) string {
		p := filepath.Join(dir, name)
		data := make([]byte, n)
		for i := range data {
			data[i] = byte(i * 7)
		}
		if err := os.WriteFile(p, data, 0o644); err != nil {
			t.Fatal(err)
		}
		return p
	}

	in := write("game.sav", mgbaSize)
	before, _ := os.ReadFile(in)
	if res, msg := convert(in); res != converted {
		t.Fatalf("mGBA save: %s", msg)
	}
	after, _ := os.ReadFile(in)
	if !bytes.Equal(before, after) {
		t.Fatal("the original was changed")
	}
	out, err := os.ReadFile(filepath.Join(dir, "game-for-Delta.sav"))
	if err != nil || !bytes.Equal(out, before[:deltaSize]) {
		t.Fatal("the copy is not the first 131,072 bytes")
	}

	ok := write("ready.sav", deltaSize)
	if res, _ := convert(ok); res != alreadyOK {
		t.Fatal("a 131,072 byte save should pass")
	}
	if _, err := os.Stat(outputPath(ok)); err == nil {
		t.Fatal("no copy is needed for a save that is already right")
	}

	for _, n := range []int{0, 65536, deltaSize - 1, deltaSize + 1, mgbaSize + 1} {
		bad := write("bad.sav", n)
		if res, _ := convert(bad); res != failed {
			t.Fatalf("%d bytes should be refused", n)
		}
		if _, err := os.Stat(outputPath(bad)); err == nil {
			t.Fatalf("%d bytes: nothing should be written", n)
		}
	}
	if res, _ := convert(filepath.Join(dir, "missing.sav")); res != failed {
		t.Fatal("a missing file should be refused")
	}
}
