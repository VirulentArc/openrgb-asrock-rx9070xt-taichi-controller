# OpenRGB ASRock RX 9070 XT Taichi Controller

Native OpenRGB controller source for the ASRock Radeon RX 9070 XT Taichi GPU RGB controller.

This is **not** a standalone OpenRGB plugin. To test it right now, you add the controller folder to an OpenRGB source checkout and rebuild OpenRGB.

## Status

Experimental native controller source.

This was created from the tested Linux console-controller results for the ASRock RX 9070 XT Taichi. The console version confirmed the RGB controller address, channel map, and Taichi-specific dummy-write behaviour, but this native OpenRGB controller still needs testing on the actual Taichi hardware.

## Replaces the old plugin approach

The earlier standalone OpenRGB plugin approach has been abandoned. This repository contains native OpenRGB controller source instead.

If this controller is eventually accepted upstream into OpenRGB, users will not need a separate plugin or a separate local patch. The card would appear as a normal OpenRGB device.

## Compatibility

Target card:

- ASRock Radeon RX 9070 XT Taichi

PCI/subsystem detector:

```text
1002:7550 / 1849:5401
```

RGB controller:

```text
I2C address: 0x36
```

Tested Taichi channel map from the console controller:

```text
6 = Top Side / Logo Lighting
7 = GPU ARGB Header
8 = Fan Lighting
```

## Taichi-specific quirk

The Taichi test script needed a dummy all-zero I2C write before applying a normal command. Without that, the first command after an animated mode could be ignored.

This native controller keeps that behaviour and sends the dummy packet before normal RGB writes.

## Install / test locally

Until this is included upstream in OpenRGB, using it requires rebuilding OpenRGB from source.

### 1. Clone or open an OpenRGB source checkout

Use an OpenRGB source tree compatible with the version you want to test.

Example:

```bash
git clone https://gitlab.com/CalcProgrammer1/OpenRGB.git
cd OpenRGB
```

### 2. Copy the controller folder into OpenRGB

From this repository, copy:

```text
Controllers/ASRockRX9070XTTaichiGPUController
```

into the OpenRGB source tree's `Controllers/` folder.

Example:

```bash
cp -r Controllers/ASRockRX9070XTTaichiGPUController /path/to/OpenRGB/Controllers/
```

### 3. Build OpenRGB

From the OpenRGB source tree:

```bash
qmake OpenRGB.pro
make -j$(nproc)
```

### 4. Run the rebuilt OpenRGB

From the OpenRGB build/source folder:

```bash
./openrgb
```

Expected device name:

```text
ASRock RX 9070 XT Taichi
```

## Removing the old plugin

If you previously installed the old standalone test plugin, remove it before testing this native controller so OpenRGB does not try to load both versions.

Linux plugin path:

```text
~/.config/OpenRGB/plugins/
```

Remove any old ASRock RX 9070 XT plugin `.so` from that folder before testing the native build.

## Current limitations

- This is native OpenRGB source, not a drop-in plugin.
- It requires rebuilding OpenRGB until/unless the controller is upstreamed.
- Native OpenRGB profile/device behaviour depends on OpenRGB's normal controller model.
- Per-zone hardware mode behaviour may still be limited by OpenRGB's controller-wide mode system.
- Direct/effects streaming mode is not implemented.

## Technical notes

The controller sends the same 12-byte packet shape used by the console controller:

```text
0x10 0x00 <channel> <mode> <R> <G> <B> <speed> <brightness> <direction> 0x1A 0x00
```

Mode values currently exposed:

```text
0x01 Off / Static
0x02 Breathing
0x03 Strobe
0x04 RGB Cycle
0x05 Random
0x07 Color Shift
0x08 Visor
0x09 Stacking
0x0A Fill Wave
0x0B Traveling Wave
0x0C Marquee Color
0x0D Marquee Random
0x0E Color Wave
0x0F Rainbow
```

Do not test unknown mode values blindly. Earlier testing on related ASRock GPU RGB controllers showed that unsupported values can freeze the RGB controller until a full cold power cycle.
