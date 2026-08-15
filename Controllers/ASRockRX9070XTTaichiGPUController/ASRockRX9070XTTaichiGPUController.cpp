/*---------------------------------------------------------*\
| ASRockRX9070XTTaichiGPUController.cpp                    |
|                                                           |
|   Driver for ASRock RX 9070 XT Taichi GPU RGB            |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include "ASRockRX9070XTTaichiGPUController.h"

#include <utility>

ASRockRX9070XTTaichiGPUController::ASRockRX9070XTTaichiGPUController(i2c_smbus_interface* bus_ptr, std::string device_name)
    : bus(bus_ptr),
      name(std::move(device_name))
{
    channels.push_back({ "ARGB Header", 0x07 });
    channels.push_back({ "Top / Logo",  0x06 });
    channels.push_back({ "Fan",         0x08 });
}

std::string ASRockRX9070XTTaichiGPUController::GetName() const
{
    return name;
}

std::string ASRockRX9070XTTaichiGPUController::GetLocation() const
{
    if(bus == nullptr)
    {
        return "I2C: unavailable";
    }

    return std::string("I2C bus ") + std::to_string(bus->bus_id) +
           " addr 0x36";
}

unsigned int ASRockRX9070XTTaichiGPUController::GetChannelCount() const
{
    return static_cast<unsigned int>(channels.size());
}

const ASRockRX9070XTTaichiGPUController::Channel& ASRockRX9070XTTaichiGPUController::GetChannel(unsigned int index) const
{
    return channels[index];
}

bool ASRockRX9070XTTaichiGPUController::WriteDummyUnlock()
{
    if(bus == nullptr)
    {
        return false;
    }

    uint8_t dummy_packet[12] =
    {
        0x10, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00,
        0x00, 0x00
    };

    return bus->i2c_write_block(I2C_ADDRESS, sizeof(dummy_packet), dummy_packet) >= 0;
}

bool ASRockRX9070XTTaichiGPUController::WriteChannel(uint8_t channel,
                                                     uint8_t mode,
                                                     uint8_t red,
                                                     uint8_t green,
                                                     uint8_t blue,
                                                     uint8_t speed,
                                                     uint8_t brightness,
                                                     uint8_t direction)
{
    if(bus == nullptr)
    {
        return false;
    }

    // Taichi quirk: after using animated modes, the next normal packet may be ignored
    // unless this all-zero dummy packet is sent first. This behaviour was confirmed
    // during console-controller testing on an RX 9070 XT Taichi.
    if(!WriteDummyUnlock())
    {
        return false;
    }

    uint8_t packet[12] =
    {
        0x10, 0x00, channel,
        mode, red, green, blue,
        speed, brightness, direction,
        0x1A, 0x00
    };

    return bus->i2c_write_block(I2C_ADDRESS, sizeof(packet), packet) >= 0;
}
