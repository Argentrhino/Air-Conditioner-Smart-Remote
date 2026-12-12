#pragma once
#include <cstdint>

namespace Pins {

// IR transceiver
constexpr uint8_t IR_TX   = 3;   // Pin 26: 3/A2
constexpr uint8_t IR_RX   = 14;  // Pin 15: 14/D3

// SPI bus
constexpr uint8_t SPI_SCK  = 23; // Pin 6: 23/SCK
constexpr uint8_t SPI_MOSI = 22; // Pin 7: 22/MOSI
constexpr uint8_t SPI_MISO = 21; // Pin 8: 21/MISO

// SD card
constexpr uint8_t SD_CS   = 5;   // Pin 24: 5/A4/LP_TX

// TFT LCD display
constexpr uint8_t LCD_CS  = 1;   // Pin 13: 1/D6
constexpr uint8_t LCD_RST = 18;  // Pin 12: 18/D7
constexpr uint8_t LCD_RS  = 4;   // Pin 25: 4/A3/LP_RX (Data/Command)
constexpr uint8_t LCD_LED = 2;   // Pin 27: 2/A1 (Backlight)


// Touch Panel
constexpr uint8_t CTP_SDA = 19;  // Pin 23: 19/SDA
constexpr uint8_t CTP_SCL = 20;  // Pin 22: 20/SCL
constexpr uint8_t CTP_INT = 6;   // Pin 30: 6/D12/LP_SDA
constexpr uint8_t CTP_RST = 7;   // Pin 31: 7/D11/LP_SCL

} // namespace Pins
