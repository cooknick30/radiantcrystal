package main

import (
	"os"
	"syscall"
	"unsafe"
)

const title = "Delta Save Converter"

var (
	user32   = syscall.NewLazyDLL("user32.dll")
	comdlg32 = syscall.NewLazyDLL("comdlg32.dll")
	msgBoxW  = user32.NewProc("MessageBoxW")
	openFile = comdlg32.NewProc("GetOpenFileNameW")
)

const (
	mbIconError = 0x10
	mbIconInfo  = 0x40

	ofnFileMustExist = 0x1000
	ofnPathMustExist = 0x800
	ofnHideReadOnly  = 0x4
	ofnExplorer      = 0x80000
)

func show(text string, icon uintptr) {
	t, _ := syscall.UTF16PtrFromString(text)
	c, _ := syscall.UTF16PtrFromString(title)
	msgBoxW.Call(0, uintptr(unsafe.Pointer(t)), uintptr(unsafe.Pointer(c)), icon)
}

// OPENFILENAMEW
type openFileName struct {
	structSize    uint32
	owner         uintptr
	instance      uintptr
	filter        *uint16
	customFilter  *uint16
	maxCustFilter uint32
	filterIndex   uint32
	file          *uint16
	maxFile       uint32
	fileTitle     *uint16
	maxFileTitle  uint32
	initialDir    *uint16
	title         *uint16
	flags         uint32
	fileOffset    uint16
	fileExtension uint16
	defExt        *uint16
	custData      uintptr
	hook          uintptr
	templateName  *uint16
	reserved      unsafe.Pointer
	reservedInt   uint32
	flagsEx       uint32
}

// pickFile shows the standard Open dialog. Empty string means cancelled.
func pickFile() string {
	filter := utf16z("mGBA save (*.sav)", "*.sav", "All files (*.*)", "*.*")
	caption, _ := syscall.UTF16PtrFromString("Pick the mGBA save to convert for Delta")
	buf := make([]uint16, 32768)
	ofn := openFileName{
		filter:  &filter[0],
		file:    &buf[0],
		maxFile: uint32(len(buf)),
		title:   caption,
		flags:   ofnFileMustExist | ofnPathMustExist | ofnHideReadOnly | ofnExplorer,
	}
	ofn.structSize = uint32(unsafe.Sizeof(ofn))
	r, _, _ := openFile.Call(uintptr(unsafe.Pointer(&ofn)))
	if r == 0 {
		return ""
	}
	return syscall.UTF16ToString(buf)
}

// utf16z joins strings with NULs and ends with a double NUL, the form the
// Open dialog's filter wants.
func utf16z(parts ...string) []uint16 {
	var out []uint16
	for _, p := range parts {
		for _, r := range p {
			out = append(out, uint16(r))
		}
		out = append(out, 0)
	}
	return append(out, 0)
}

func main() {
	files := os.Args[1:]
	if len(files) == 0 {
		f := pickFile()
		if f == "" {
			return
		}
		files = []string{f}
	}
	text, bad := convertAll(files)
	if bad {
		show(text, mbIconError)
		os.Exit(1)
	}
	show(text, mbIconInfo)
}
