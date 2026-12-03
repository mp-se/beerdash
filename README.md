# BeerDash

E-ink companion for BrewGraph. Shows what is on tap (up to 4 kegs: beer name, style, ABV and a rough level of how
much is left) on a Waveshare ESP32-S3-ePaper-3.97 (800x480, black/white). Enter your BrewGraph public token in the
web ui (Integration - BrewGraph). Without a token, sample data is shown.

Documentation: https://mp-se.github.io/beerdash/

## Build and flash

```bash
cd ui && npm install && npm run build && cd ..   # optional, html/ already contains a built ui
pio run -e beerdash-epd397
pio run -t upload -e beerdash-epd397
```

First start: the device opens the wifi access point `beerdash` (password `password`), connect and open
http://192.168.4.1 to configure wifi. A double reset also enters this mode.

## Web ui

Same look and structure as GravityMon: Home (kegs), Kegs, Device, Other (serial console, backup, firmware update).
Development: `cd ui && npm run mock` (fake device) and `npm run dev`.
