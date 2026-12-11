# Delta Save Converter

Makes a save from mGBA load in Delta.

mGBA writes this game's save as 131,088 bytes: the 128 KB save plus 16 bytes of
clock data. Delta's GBA core only reads a save of an exact size it knows and
silently ignores anything else, so the game starts with no CONTINUE. This tool
writes a copy with the 16 extra bytes removed. The original is never changed.

## Use (Windows)

Drag a `.sav` onto `DeltaSaveConverter.exe`, or double-click the exe and pick
the file. It writes `name-for-Delta.sav` beside the original. In Delta,
long-press the game, choose Import Save File and pick that copy, then open the
game normally (not from a save state).

- A save that is already 131,072 bytes needs nothing and is left alone.
- Any other size is refused with a message, and nothing is written.

Going the other way (Delta to mGBA) needs no conversion.

## Build

Needs Go 1.21 or newer, nothing else.

    GOOS=windows GOARCH=amd64 CGO_ENABLED=0 go build -trimpath -ldflags "-H windowsgui -s -w" -o DeltaSaveConverter.exe .

On Mac or Linux, `go build` gives a command-line version:
`delta-save file.sav`.

    go test ./...
