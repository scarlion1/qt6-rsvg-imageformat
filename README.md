# qt6-rsvg-imageformat

[![Build and Test](https://github.com/scarlion1/qt6-rsvg-imageformat/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/scarlion1/qt6-rsvg-imageformat/actions/workflows/ci.yml)

A lightweight Qt 6 `QImageIOPlugin` backed by [`librsvg`](https://gitlab.gnome.org/GNOME/librsvg) that brings full SVG 2 and CSS3 color support (including `hsl()`, `hsla()`, modern gradients, and filters) to Qt applications on Linux.

## Why does this exist?

Qt's built-in `QtSvg` (`libqsvg.so`) targets the older SVG 1.1 Tiny specification and does not parse CSS3 color formats like `hsl()`. When opening modern SVGs—such as files from Wikimedia Commons—in Qt-based applications like **Dolphin**, **Gwenview**, or **qimgv**, unsupported `hsl()` fills silently fall back to solid black (`#000000`).

Because Qt loads image format plugins alphabetically (`libqrsvg.so` sorts before `libqsvg.so`), installing this plugin overrides `QImageReader` for `.svg` and `.svgz` files without touching `QSvgRenderer`—keeping KDE Plasma desktop/panel icons fast and intact while fixing file previews and image viewers.

## Features

- Full CSS3 color & SVG 2 rendering via `librsvg-2.0`
- Crisp HiDPI and arbitrary zoom rendering via `QImageIOHandler::ScaledSize`
- Proper aspect-ratio detection from `viewBox` when explicit `width`/`height` attributes are omitted
- Automatic multiarch Qt 6 plugin directory detection via CMake

## Dependencies

### Debian / Ubuntu
```bash
sudo apt update
sudo apt install build-essential cmake pkg-config qt6-base-dev librsvg2-dev
```

### Fedora
```bash
sudo dnf install gcc-c++ cmake pkgconf-pkg-config qt6-qtbase-devel librsvg2-devel
```

### Arch Linux
```bash
sudo pacman -S base-devel cmake pkgconf qt6-base librsvg
```

## Build & Install

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
sudo cmake --install build
```

Clear KDE/Qt's thumbnail cache so Dolphin and Gwenview regenerate existing SVG thumbnails:

```bash
rm -rf ~/.cache/thumbnails/*
```

## Packaging & Prebuilt Releases

### Debian / Ubuntu
Prebuilt `.deb` packages are attached to each [GitHub Release](../../releases). Install with `apt`:

```bash
sudo apt install ./qtrsvgplugin-*-Linux.deb
```

Or build a `.deb` locally from source:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
cd build && cpack -G DEB
```

### Arch Linux / EndeavourOS
Prebuilt `.pkg.tar.zst` packages are attached to each [GitHub Release](../../releases), or you can build and install directly from the included `PKGBUILD`:

```bash
cd packaging/arch
makepkg -si
```

### Post-Install (All Distros)
Clear your thumbnail cache so Dolphin and other Qt apps regenerate SVG previews using `librsvg`:

```bash
rm -rf ~/.cache/thumbnails/*
```


## License

GNU General Public License v3.0 (GPLv3).  See [LICENSE](LICENSE) for details.
