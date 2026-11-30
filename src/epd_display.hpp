/*
 * BeerDash
 * Copyright (c) 2026 Magnus
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */
#ifndef SRC_EPD_DISPLAY_HPP_
#define SRC_EPD_DISPLAY_HPP_

#if defined(ENABLE_EPD)

#include <Adafruit_GFX.h>
#include <SPI.h>

// Pins for Waveshare ESP32-S3-ePaper-3.97 (see
// https://docs.waveshare.com/ESP32-S3-ePaper-3.97)
constexpr int EPD_SCK_PIN = 11;
constexpr int EPD_MOSI_PIN = 12;
constexpr int EPD_CS_PIN = 10;
constexpr int EPD_DC_PIN = 9;
constexpr int EPD_RST_PIN = 46;
constexpr int EPD_BUSY_PIN = 3;  // HIGH = busy, LOW = idle

// BOOT button (active low). Wakes the device from deep sleep, the rotary buttons are on an I2C IO
// expander and cannot wake the chip.
constexpr int WAKE_BUTTON_PIN = 0;

constexpr int EPD_WIDTH = 800;
constexpr int EPD_HEIGHT = 480;

constexpr uint16_t EPD_BLACK = 0;
constexpr uint16_t EPD_WHITE = 1;

// 800x480 black/white e-paper. Draws into a 1 bit frame buffer (1 = white,
// 0 = black, MSB first, row major) using Adafruit_GFX. Call refresh() to push
// the buffer to the panel. The update takes several seconds and blocks.
class EpdDisplay : public Adafruit_GFX {
 private:
  SPIClass _spi;
  uint8_t* _buffer = nullptr;

  static constexpr size_t BYTES_PER_ROW = (EPD_WIDTH + 7) / 8;
  static constexpr size_t BUFFER_SIZE = BYTES_PER_ROW * EPD_HEIGHT;

  void reset();
  void waitBusy();
  void sendCommand(uint8_t cmd);
  void sendData(uint8_t data);
  void sendData(const uint8_t* data, size_t len);
  void initPanel();
  void writePlane(uint8_t cmd);

 public:
  EpdDisplay();
  ~EpdDisplay() override;

  bool begin();
  bool isReady() const { return _buffer != nullptr; }

  void drawPixel(int16_t x, int16_t y, uint16_t color) override;
  void fillScreen(uint16_t color) override;

  // Full refresh of the panel, puts the panel in deep sleep afterwards.
  void refresh();
  void sleep();
};

#endif  // ENABLE_EPD

#endif  // SRC_EPD_DISPLAY_HPP_

// EOF
