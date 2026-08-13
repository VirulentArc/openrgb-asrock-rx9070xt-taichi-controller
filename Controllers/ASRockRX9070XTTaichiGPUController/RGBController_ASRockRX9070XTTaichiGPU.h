/*---------------------------------------------------------*\
| RGBController_ASRockRX9070XTTaichiGPU.h                  |
|                                                           |
|   RGBController for ASRock RX 9070 XT Taichi GPU         |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <cstdint>

#include "RGBController.h"
#include "ASRockRX9070XTTaichiGPUController.h"

class RGBController_ASRockRX9070XTTaichiGPU : public RGBController
{
public:
    explicit RGBController_ASRockRX9070XTTaichiGPU(ASRockRX9070XTTaichiGPUController* controller_ptr);
    ~RGBController_ASRockRX9070XTTaichiGPU() override;

    void SetupZones() override;
    void ResizeZone(int zone, int new_size) override;
    void DeviceUpdateLEDs() override;
    void UpdateZoneLEDs(int zone) override;
    void UpdateSingleLED(int led) override;
    void DeviceUpdateMode() override;

private:
    ASRockRX9070XTTaichiGPUController* controller;

    void AddHardwareMode(const char* name,
                         uint8_t value,
                         unsigned int flags,
                         unsigned int color_mode);
};
