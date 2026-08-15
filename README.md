# OpenRGB ASRock RX 9070 XT Taichi Controller

Native OpenRGB controller source for the ASRock Radeon RX 9070 XT Taichi GPU RGB controller.

## What this is

This repository adds native OpenRGB support for the ASRock Radeon RX 9070 XT Taichi GPU RGB controller.

The controller is compiled into OpenRGB. After installation, OpenRGB opens normally from the existing app menu, autostart entry, or `openrgb` command.

This is the Taichi version of the native controller install model used by the Steel Legend controller. It uses the same tested OpenRGB source commit instead of whichever OpenRGB branch happens to be current.


## Versioning

Taichi versions are separate from Steel Legend versions.

This package is `0.1.1-native-test` because the Taichi native controller is still a hardware test package. It uses the install/build model that was proven on the Steel Legend controller, but the Taichi runtime result still needs confirmation on Taichi hardware.

## Supported hardware

Test target:

```text
ASRock Radeon RX 9070 XT Taichi
RGB controller on the AMDGPU OEM I2C bus
Default RGB controller address: 0x36
```

Known Taichi zones from console-controller testing:

```text
ARGB Header = channel 7
Top / Logo  = channel 6
Fan         = channel 8
```

## Taichi-specific behaviour

Console-controller testing showed that the Taichi can ignore the next normal RGB command after an animated mode unless an all-zero dummy packet is sent first.

This native controller sends that dummy packet before normal RGB writes.

## Platform support

The controller source is for Linux OpenRGB builds.

The installer currently supports Arch-based distributions, including CachyOS and Arch Linux. It uses `pacman` to install build dependencies, rebuilds OpenRGB with this controller added, then replaces the installed OpenRGB binary.

Other Linux distributions may work, but they need the equivalent OpenRGB build dependencies installed manually. See the distro dependency notes below.

Windows is not supported by this installer.

## Install

Run this command:

```bash
curl -fsSL https://raw.githubusercontent.com/VirulentArc/openrgb-asrock-rx9070xt-taichi-controller/main/install.sh -o /tmp/openrgb-asrock-taichi-install.sh && bash /tmp/openrgb-asrock-taichi-install.sh
```

Then open OpenRGB normally.

## Manual bus or address override

The installer tries to detect the AMDGPU OEM I2C bus and confirms the RGB controller address.

Known Taichi default:

```text
address 0x36
```

The first Taichi tester reported the AMDGPU OEM bus as `i2c-8`. If automatic detection does not pick the right bus, force it:

```bash
ASROCK_RX9070XT_TAICHI_I2C_BUS=8 bash /tmp/openrgb-asrock-taichi-install.sh
```

To force both bus and address:

```bash
ASROCK_RX9070XT_TAICHI_I2C_BUS=8 ASROCK_RX9070XT_TAICHI_I2C_ADDR=0x36 bash /tmp/openrgb-asrock-taichi-install.sh
```

The shorter generic variable names are also accepted:

```bash
ASROCK_RX9070XT_I2C_BUS=8 ASROCK_RX9070XT_I2C_ADDR=0x36 bash /tmp/openrgb-asrock-taichi-install.sh
```

## Uninstall

Run this command:

```bash
curl -fsSL https://raw.githubusercontent.com/VirulentArc/openrgb-asrock-rx9070xt-taichi-controller/main/uninstall.sh -o /tmp/openrgb-asrock-taichi-uninstall.sh && bash /tmp/openrgb-asrock-taichi-uninstall.sh
```

This restores the OpenRGB binary that was backed up during install.

## Distro dependency notes

The one-command installer handles these automatically on Arch-based distributions.

For other Linux distributions, install the equivalent OpenRGB build dependencies before using the source manually.

Debian / Ubuntu:

```bash
sudo apt install git build-essential pkgconf qtbase5-dev qttools5-dev-tools libusb-1.0-0-dev libhidapi-dev libmbedtls-dev i2c-tools
```

Fedora:

```bash
sudo dnf install git gcc-c++ make pkgconf-pkg-config qt5-qtbase-devel qt5-linguist hidapi-devel libusbx-devel mbedtls-devel i2c-tools
```

openSUSE:

```bash
sudo zypper install git gcc-c++ make pkgconf-pkg-config libqt5-qtbase-devel libqt5-linguist libusb-1_0-devel hidapi-devel mbedtls-devel i2c-tools
```

## Build notes

The installer builds OpenRGB from this tested commit:

```text
4306603a28c86e91f4dd4f89b41efd3005f0b810
```

Do not manually copy this controller into an arbitrary current OpenRGB branch and expect it to build. OpenRGB's native controller APIs have changed across versions. The installer uses the tested commit so the controller source and OpenRGB API match.

Build files are placed under:

```text
/usr/local/src/openrgb-asrock-taichi
```

Install state and binary backups are placed under:

```text
/usr/local/share/openrgb-asrock-taichi
```

The installed OpenRGB binary is replaced at:

```text
/usr/bin/openrgb
```

## Logs

The installer writes build logs here:

```text
/tmp/openrgb-asrock-qmake.log
/tmp/openrgb-asrock-build.log
/tmp/openrgb-asrock-devices.log
```

## License

GPL-2.0-or-later, matching OpenRGB.
