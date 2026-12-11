// Delta Save Converter: makes an mGBA save loadable in Delta.
//
// mGBA writes a 128 KB flash save followed by 16 bytes of real-time-clock
// data (131,088 bytes). Delta's GBA core (VBA-M) only reads a save whose size
// is exactly one it knows, and silently ignores anything else, so the game
// shows no CONTINUE. Keeping the first 131,072 bytes is all it takes.
//
// The original file is never written to.
package main

import (
	"fmt"
	"os"
	"path/filepath"
	"strings"
)

const (
	deltaSize = 131072         // 128 KB flash, what Delta wants
	mgbaSize  = deltaSize + 16 // plus mGBA's clock trailer
	suffix    = "-for-Delta"
)

type outcome int

const (
	converted outcome = iota // trimmed copy written
	alreadyOK                // already 131,072 bytes, nothing to do
	failed                   // wrong size or could not read/write
)

// outputPath gives "name-for-Delta.sav" beside "name.sav".
func outputPath(in string) string {
	ext := filepath.Ext(in)
	return strings.TrimSuffix(in, ext) + suffix + ext
}

// convert handles one file and returns what happened and a line for the user.
func convert(in string) (outcome, string) {
	name := filepath.Base(in)
	info, err := os.Stat(in)
	if err != nil {
		return failed, fmt.Sprintf("%s: could not open it (%v).", name, err)
	}
	if info.IsDir() {
		return failed, fmt.Sprintf("%s: that is a folder, not a save file.", name)
	}
	switch info.Size() {
	case deltaSize:
		return alreadyOK, fmt.Sprintf("%s: already the right size for Delta (131,072 bytes). Import it as it is.", name)
	case mgbaSize:
	default:
		return failed, fmt.Sprintf("%s: not converted. It is %s bytes, and an mGBA save for this game is 131,088 bytes. "+
			"Check that this is the .sav file (not a save state such as .ss1, and not the .gba).", name, commas(info.Size()))
	}
	data, err := os.ReadFile(in)
	if err != nil {
		return failed, fmt.Sprintf("%s: could not read it (%v).", name, err)
	}
	if len(data) != mgbaSize {
		return failed, fmt.Sprintf("%s: the file changed while it was being read. Close mGBA and try again.", name)
	}
	out := outputPath(in)
	// Write to a temporary file first so a failed write never leaves a
	// half-made save that looks finished.
	tmp := out + ".tmp"
	if err := os.WriteFile(tmp, data[:deltaSize], 0o644); err != nil {
		os.Remove(tmp)
		return failed, fmt.Sprintf("%s: could not write the copy (%v).", name, err)
	}
	os.Remove(out)
	if err := os.Rename(tmp, out); err != nil {
		os.Remove(tmp)
		return failed, fmt.Sprintf("%s: could not write the copy (%v).", name, err)
	}
	return converted, fmt.Sprintf("%s: done. Made %s in the same folder. Import that one into Delta.", name, filepath.Base(out))
}

// convertAll handles every file and returns the text to show and whether
// anything failed.
func convertAll(files []string) (string, bool) {
	var lines []string
	bad := false
	for _, f := range files {
		res, msg := convert(f)
		if res == failed {
			bad = true
		}
		lines = append(lines, msg)
	}
	return strings.Join(lines, "\n\n"), bad
}

func commas(n int64) string {
	s := fmt.Sprint(n)
	for i := len(s) - 3; i > 0; i -= 3 {
		s = s[:i] + "," + s[i:]
	}
	return s
}
