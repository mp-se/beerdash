Welcome to BeerDash
###################

.. note::
  This documentation reflects **v0.1.0**.

What is BeerDash?
-----------------

BeerDash is a battery powered e-ink display for your kegerator. It is a companion to BrewGraph and shows
what is on tap; up to 4 kegs with beer name, style, ABV and a rough indication of how much beer is left.

The display only updates now and then and sleeps in between, so a battery lasts a long time. Data is fetched
from the public tap list in BrewGraph, the only thing that needs to be configured is your public token.

.. image:: images/dash.jpeg
  :width: 600
  :alt: BeerDash showing two kegs

The software runs on the Waveshare ESP32-S3-ePaper-3.97 (800x480, black/white). See :ref:`hardware`.

The github repository can be found here; `BeerDash on Github <https://github.com/mp-se/beerdash>`_

.. note::
  I don't take responsibility for any errors or issues caused by the software or hardware.
  The software is provided as-is.

Credits to
----------

This software uses the following libraries:

* https://github.com/mp-se/espframework

  Shared code for config, wifi, web server, firmware update and logging.

* https://github.com/adafruit/Adafruit-GFX-Library

  Drawing text and shapes in the frame buffer for the e-paper display.

* https://github.com/bblanchon/ArduinoJson

  Json parser/creator used in configuration files and API's.

* https://github.com/ESP32Async/ESPAsyncWebServer

  Web server for the user interface.

.. toctree::
   :maxdepth: 2
   :caption: Contents:

   functionality
   installation
   configuration
   hardware
   services
   license
   q_and_a

Indices and tables
==================

* :ref:`genindex`
* :ref:`search`
