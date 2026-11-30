# colorPick

Minimal CLI color picker for KDE Plasma (KWin) using `sd-bus` (`libsystemd`). Calls `org.kde.kwin.ColorPicker.pick` over the user D-Bus session and prints the selected pixel's color as a color preview swatch, ARGB values, and a hex code.

## Requirements

- KDE Plasma (KWin)
- C compiler (`gcc` or `cc`), `make`, `pkg-config`
- `libsystemd` development headers
- A terminal with 24-bit (truecolor) support for the color preview

## Build & Install

```sh
make
make install
```

By default, `make install` installs `colorPick` to `~/.local/bin/colorPick`.

For a system-wide install:

```sh
sudo make install PREFIX=/usr/local
```

To uninstall or clean build artifacts:

```sh
make uninstall
make clean
```

## Usage

```sh
colorPick
```

Click any pixel on screen. The output shows a preview swatch of the picked color, its ARGB values, and its hex code:

```text
Color : ██
argb : 255, 30, 41, 59
Hex : #1E293B
```

The swatch is drawn using ANSI truecolor escape sequences (`\x1b[48;2;R;G;Bm`). In terminals without truecolor support it may show up in the wrong color or not at all.
