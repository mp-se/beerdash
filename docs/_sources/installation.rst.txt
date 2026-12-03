.. _installation:

Software Installation
#####################

Web Flasher
===========

The device is flashed with the web flasher, which is shared with my other projects. You will find it here;
`Web Flasher <https://www.gravitymon.com/flasher/index.html>`_

Connect the device with a USB-C cable, select BeerDash and the Waveshare ESP32-S3-ePaper-3.97 board and follow the
instructions. The flasher can also configure wifi over the serial connection.

.. warning::

  Using the web flasher will erase the full device before flashing so make sure settings are backed up. For upgrades use
  the firmware feature in the software, see below.

Binaries
========

The firmware files are available in the ``/bin`` directory of the repository. The web flasher uses these;

* **firmware32s3-epd397.bin**

  The release build for the Waveshare ESP32-S3-ePaper-3.97, together with ``partitions32s3-epd397.bin``.

Updating firmware
=================

When the device is in config mode (see :ref:`config_mode`) a new firmware can be uploaded in the web interface under
Other - Firmware.

Serial Monitoring
=================

Logs are sent on the USB serial port. Use a baud rate of 115200, 8N1. The log is also available in the web interface
under Other - Serial.

.. _setup_wifi:

Configuring WIFI
================

When the device is flashed it needs a WIFI configuration. If none exists it enters wifi setup mode, creates an
access point called ``beerdash`` with the password ``password`` and shows this on the display.

Connect to this AP and enter the SSID and password for your network. If the web page doesn't open automatically
open **http://192.168.4.1** in the browser.

If you need to enter the wifi setup mode again, press the reset button twice in a row.

Only 2.4Ghz networks are supported by the esp.

WIFI settings can be found under Device - WIFI in the menu.

.. _setup_ip:

Finding the device address
==========================

The address is shown on the display in config mode. If your computer supports mDNS you can also use the name shown
there, for example ``http://beerdash123456.local``.
