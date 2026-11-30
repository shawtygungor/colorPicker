# colorPick

Minimal CLI color picker for KDE Plasma (KWin) using `sd-bus` (`libsystemd`). Calls `org.kde.kwin.ColorPicker.pick` over the user D-Bus session and prints the selected pixel's color.

## Requirements

- KDE Plasma (KWin)
- C compiler (`gcc` or `cc`), `make`, `pkg-config`
- `libsystemd` development headers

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

Click any pixel on screen. Output prints the ARGB value:

```text
argb(30, 41, 59)
```
