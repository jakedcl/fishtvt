# Future ideas

These came from the Bobber Stuff doc and the Nov 18 build plan. They are not required for the first sealed v1 unless the team later says so.

From the project doc ("FUTURE SHIT" and puck notes):

- GPS
- Water temperature
- Barometric pressure (written with a question mark in the doc)
- Boat compatibility
- Orientation sensor (the plan already uses the kit GY-521 for tilt logging in puck v1)
- Battery-percentage sensor (the plan already reserves a GPIO for battery sense)
- Design a custom PCB
- 3D-printed waterproof puck with gaskets/silicone, a fishing-line eyelet, a functional transducer mount, and an antenna solution

From the build plan app and field sections (v3 / phase 8 stretch):

- Native iOS app (browsers block GPS on a plain `http` page, so geotagging needs a native app or a Mac relay)
- GPS bathymetry map
- Temperature profile (a DS18B20 is already in the spare-pin plan)
- Bottom hardness
- Dual frequency
- ML fish classifier
- NMEA output
- Recorded-session detection tuning (the plan says to record a real lake session early, then work offline)
- A short mast, or an ESP-NOW long-range relay ESP32 on shore (the team has three ESP32s), or a WROOM-1U board with an external antenna, if the water-level Wi‑Fi range is too short
- OpenEcho v003 board (different hardware; not what is in hand)

Puck v1 in the phased plan already includes a leak-tested shell, a potted transducer, a top antenna, a charging port, tilt logging, and a float test. That is the next mechanical milestone, not a far-future idea.
