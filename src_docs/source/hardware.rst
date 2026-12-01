.. _hardware:

Hardware
########

Waveshare ESP32-S3-ePaper-3.97
==============================

Documentation: https://docs.waveshare.com/ESP32-S3-ePaper-3.97

* ESP32-S3R8, 16MB flash, 8MB PSRAM
* 800x480 black/white e-paper (full refresh only, about 4 seconds)
* Power chip with battery gauge (I2C), connector for a Li-ion battery
* Buttons: BOOT, reset and a rotary selector

Display pins: SCK=11, MOSI=12, CS=10, DC=9, RST=46, BUSY=3.

Battery
=======

A single cell Li-ion battery can be connected to the battery connector. The level is shown on the display. Without a
battery the indicator is hidden.

Buttons
=======

* **BOOT** wakes the device from deep sleep and starts config mode, see :ref:`config_mode`.
* **Reset** restarts the device. Press twice in a row to enter wifi setup mode.
