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
#if defined(ENABLE_EPD)

#include <epd_display.hpp>
#include <log.hpp>

// The init and update sequence is taken from the Waveshare demo for this board
// (EPD_3in97.cpp in https://github.com/waveshareteam/ESP32-S3-ePaper-3.97)

constexpr uint32_t EPD_SPI_SPEED = 10000000;  // 10 MHz
constexpr uint32_t EPD_BUSY_TIMEOUT_MS = 20000;

EpdDisplay::EpdDisplay() : Adafruit_GFX(EPD_WIDTH, EPD_HEIGHT), _spi(HSPI) {}

EpdDisplay::~EpdDisplay() {
  if (_buffer) free(_buffer);
}

bool EpdDisplay::begin() {
  if (_buffer) return true;

  // Prefer PSRAM, but the buffer is small enough (48 kB) to fit in heap
  _buffer = static_cast<uint8_t*>(ps_malloc(BUFFER_SIZE));
  if (!_buffer) _buffer = static_cast<uint8_t*>(malloc(BUFFER_SIZE));
  if (!_buffer) {
    Log.error(F("EPD : Failed to allocate frame buffer (%d bytes)." CR), BUFFER_SIZE);
    return false;
  }

  pinMode(EPD_BUSY_PIN, INPUT);
  pinMode(EPD_RST_PIN, OUTPUT);
  pinMode(EPD_DC_PIN, OUTPUT);
  pinMode(EPD_CS_PIN, OUTPUT);
  digitalWrite(EPD_CS_PIN, HIGH);

  _spi.begin(EPD_SCK_PIN, -1, EPD_MOSI_PIN, -1);

  fillScreen(EPD_WHITE);
  return true;
}

void EpdDisplay::drawPixel(int16_t x, int16_t y, uint16_t color) {
  if (!_buffer || x < 0 || y < 0 || x >= EPD_WIDTH || y >= EPD_HEIGHT) return;

  uint8_t* p = &_buffer[y * BYTES_PER_ROW + (x >> 3)];
  const uint8_t mask = 0x80 >> (x & 7);
  if (color)
    *p |= mask;
  else
    *p &= ~mask;
}

void EpdDisplay::fillScreen(uint16_t color) {
  if (_buffer) memset(_buffer, color ? 0xFF : 0x00, BUFFER_SIZE);
}

void EpdDisplay::reset() {
  digitalWrite(EPD_RST_PIN, HIGH);
  delay(20);
  digitalWrite(EPD_RST_PIN, LOW);
  delay(2);
  digitalWrite(EPD_RST_PIN, HIGH);
  delay(20);
}

void EpdDisplay::waitBusy() {
  delay(100);
  const uint32_t start = millis();
  while (digitalRead(EPD_BUSY_PIN) == HIGH) {
    if (millis() - start > EPD_BUSY_TIMEOUT_MS) {
      Log.error(F("EPD : Timeout waiting for panel." CR));
      return;
    }
    delay(10);
  }
}

void EpdDisplay::sendCommand(uint8_t cmd) {
  _spi.beginTransaction(SPISettings(EPD_SPI_SPEED, MSBFIRST, SPI_MODE0));
  digitalWrite(EPD_DC_PIN, LOW);
  digitalWrite(EPD_CS_PIN, LOW);
  _spi.transfer(cmd);
  digitalWrite(EPD_CS_PIN, HIGH);
  _spi.endTransaction();
}

void EpdDisplay::sendData(uint8_t data) { sendData(&data, 1); }

void EpdDisplay::sendData(const uint8_t* data, size_t len) {
  _spi.beginTransaction(SPISettings(EPD_SPI_SPEED, MSBFIRST, SPI_MODE0));
  digitalWrite(EPD_DC_PIN, HIGH);
  digitalWrite(EPD_CS_PIN, LOW);
  _spi.writeBytes(data, len);
  digitalWrite(EPD_CS_PIN, HIGH);
  _spi.endTransaction();
}

void EpdDisplay::initPanel() {
  reset();
  waitBusy();
  sendCommand(0x12);  // SWRESET
  waitBusy();

  sendCommand(0x18);  // Temperature sensor, internal
  sendData(0x80);

  sendCommand(0x0C);  // Booster soft start
  const uint8_t softStart[] = {0xAE, 0xC7, 0xC3, 0xC0, 0x80};
  sendData(softStart, sizeof(softStart));

  sendCommand(0x01);  // Driver output control
  sendData((EPD_HEIGHT - 1) % 256);
  sendData((EPD_HEIGHT - 1) / 256);
  sendData(0x02);

  sendCommand(0x3C);  // Border waveform
  sendData(0x01);

  sendCommand(0x11);  // Data entry mode
  sendData(0x01);

  sendCommand(0x44);  // RAM X start/end
  sendData(0x00);
  sendData(0x00);
  sendData((EPD_WIDTH - 1) % 256);
  sendData((EPD_WIDTH - 1) / 256);

  sendCommand(0x45);  // RAM Y start/end
  sendData((EPD_HEIGHT - 1) % 256);
  sendData((EPD_HEIGHT - 1) / 256);
  sendData(0x00);
  sendData(0x00);

  sendCommand(0x4E);  // RAM X counter
  sendData(0x00);
  sendData(0x00);

  sendCommand(0x4F);  // RAM Y counter
  sendData(0x00);
  sendData(0x00);
  waitBusy();
}

void EpdDisplay::writePlane(uint8_t cmd) {
  sendCommand(cmd);
  // Send in chunks, keeps SPI transactions short
  constexpr size_t CHUNK = BYTES_PER_ROW * 8;
  for (size_t i = 0; i < BUFFER_SIZE; i += CHUNK) {
    sendData(_buffer + i, min(CHUNK, BUFFER_SIZE - i));
  }
}

void EpdDisplay::refresh() {
  if (!_buffer) return;

  Log.notice(F("EPD : Updating display." CR));
  const uint32_t start = millis();

  initPanel();
  writePlane(0x24);  // Current image
  writePlane(0x26);  // Previous image (keeps later partial updates consistent)

  sendCommand(0x22);  // Display update control, full refresh
  sendData(0xF7);
  sendCommand(0x20);  // Activate
  waitBusy();

  sleep();
  Log.notice(F("EPD : Display updated in %d ms." CR), millis() - start);
}

void EpdDisplay::sleep() {
  sendCommand(0x10);  // Deep sleep
  sendData(0x01);
  delay(100);
}

#endif  // ENABLE_EPD

// EOF
