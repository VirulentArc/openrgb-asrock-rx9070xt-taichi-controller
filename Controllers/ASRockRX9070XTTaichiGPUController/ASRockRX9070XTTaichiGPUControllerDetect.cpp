/*---------------------------------------------------------*\
| ASRockRX9070XTTaichiGPUControllerDetect.cpp              |
|                                                           |
|   Detector for ASRock RX 9070 XT Taichi GPU RGB          |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include "Detector.h"
#include "LogManager.h"
#include "ResourceManager.h"
#include "ASRockRX9070XTTaichiGPUController.h"
#include "RGBController_ASRockRX9070XTTaichiGPU.h"
#include "i2c_smbus.h"

#include <cstdint>
#include <string>
#include <vector>

extern "C"
{
#if defined(__GNUC__)
__attribute__((used, visibility("default")))
#endif
const char* ASROCK_RX9070XT_TAICHI_BUILD_MARKER = "ASRock RX 9070 XT Taichi";
}

namespace
{
    static constexpr uint8_t ASROCK_RX9070XT_RGB_ADDRESS        = 0x36;
    static constexpr int     ASROCK_RX9070XT_TAICHI_TEST_BUS_ID = 8;
}

void DetectASRockRX9070XTTaichiGPUControllers(std::vector<i2c_smbus_interface*>& busses)
{
    for(i2c_smbus_interface* bus : busses)
    {
        if(bus == nullptr)
        {
            continue;
        }

        // Local native test detector:
        // The tested Taichi controller was found on the AMDGPU OEM I2C bus at address 0x36.
        // The installer patches this bus number after detecting the target system's OEM bus.
        if(bus->bus_id != ASROCK_RX9070XT_TAICHI_TEST_BUS_ID)
        {
            continue;
        }

        const std::string name = "ASRock RX 9070 XT Taichi";

        ASRockRX9070XTTaichiGPUController* controller = new ASRockRX9070XTTaichiGPUController(bus, name);
        RGBController_ASRockRX9070XTTaichiGPU* rgb_controller = new RGBController_ASRockRX9070XTTaichiGPU(controller);

        LOG_INFO("[%s] Registering ASRock RX 9070 XT Taichi RGB controller on I2C bus %d address 0x%02X",
                 name.c_str(), bus->bus_id, ASROCK_RX9070XT_RGB_ADDRESS);

        ResourceManager::get()->RegisterRGBController(rgb_controller);
        return;
    }
}

REGISTER_I2C_DETECTOR("ASRock RX 9070 XT Taichi", DetectASRockRX9070XTTaichiGPUControllers);
