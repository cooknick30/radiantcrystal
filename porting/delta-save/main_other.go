//go:build !windows

package main

import (
	"fmt"
	"os"
)

// Command-line form for Mac and Linux: delta-save file.sav [more.sav ...]
func main() {
	if len(os.Args) < 2 {
		fmt.Println("usage: delta-save file.sav [more.sav ...]")
		os.Exit(2)
	}
	text, bad := convertAll(os.Args[1:])
	fmt.Println(text)
	if bad {
		os.Exit(1)
	}
}
