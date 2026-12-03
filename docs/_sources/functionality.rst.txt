.. _functionality:

Functionality
#############

Display
=======

The display shows one column per keg (1-4 kegs). With few kegs the text and the level indicator are scaled up to
fill the screen. Each keg shows:

* Beer name, style and ABV
* A rough level in quarter steps (Full, About 3/4, About half, About 1/4, Nearly empty). The exact volume is not
  important, so the indicator only moves when the level has changed a quarter.

The header shows when the data was updated and the battery level (hidden if no battery is connected). If no token
has been entered, sample data is shown and marked as such in the header.

Layouts are selected by number in the web ui (Device - Display). Layout 0 is the default.

The panel is always fully refreshed (about 4 seconds) to avoid ghosting, so the update interval should be at least
1 minute.

.. _deep_sleep:

Deep sleep and updates
======================

With deep sleep enabled (default) the device does the following:

* On power on and on a timer wake up it connects to wifi, fetches the tap list, updates the display and goes to sleep
  again. The web user interface is not started.
* The time between updates is set by the refresh interval (default 15 minutes).
* If the tap list cannot be fetched the display keeps the last picture.

.. _config_mode:

Config mode
===========

To reach the web user interface while the device is sleeping, press the **BOOT** button. The device wakes up, shows
``CONFIG`` in the header together with the address and starts the web server.

When there have been no requests to the user interface for 5 minutes the device updates the display and goes back
to sleep. The status polling the user interface does in the background does not count as use.

If deep sleep is disabled the device stays awake with the web interface available and updates on the interval.

.. _wifi_setup_mode:

Wifi setup mode
===============

The device enters wifi setup mode and stays awake when:

* there is no wifi configuration
* the reset button is pressed twice in a row (double reset)
* the saved wifi cannot be connected when started in config mode

The display shows the access point to connect to and the address to open. See :ref:`setup_wifi`.

Battery
=======

The battery level is read from the power chip on the board and shown in the upper right corner. It is hidden when no
battery is connected.
