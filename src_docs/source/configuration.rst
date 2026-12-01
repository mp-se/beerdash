.. _configuration:

Configuration
#############

The web user interface is available in config mode (press BOOT, see :ref:`config_mode`).

Home
====

Shows the kegs and their level as they are on the display, plus status information.

Device
======

Settings
--------

* **Timezone** used for the time shown on the display, selected from a list.

Display
-------

* **Deep sleep** on (default) means the device sleeps between updates, see :ref:`deep_sleep`.
* **Layout** the screen layout, by number.
* **Refresh interval** minutes between display updates (1-1440, default 15). Keep it at 1 minute or more since
  every update is a full refresh of the e-paper.

Wifi
----

Wifi settings. See :ref:`setup_wifi`.

Integration
===========

BrewGraph
---------

See :ref:`services`.

Other
=====

Serial console, backup/restore of the configuration, firmware update and factory reset. A factory reset keeps the
wifi settings.
