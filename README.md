# chem501-project-breath
Working code to convert an Arduino into a dectector for TVOCs

# To run this code
 You'll need your own arduino_secrets.h file it should look like this:
    #define SECRET_SSID "[]"        // your network SSID (name)
    #define SECRET_PASS "[]"     // your network password (use for WPA, or use as key for WEP)
    #define SECRET_SERVER "xxxxxxxxxxx.cedalo.cloud"

Additionally, to allow for specific identification of TVOCs you'll need to calibrate your Nicla device using the BME AI Studio (Bosch Sensortec). You will also need to allow the device to reach an accuracy value of 3.0 before taking results

# BSEC Reading meanings
    1) IAQ (Indoor Air Quality) gives a measurement of the relative change in amibent TVOC (Total Volatile Organic Compounds) scaling from 0-500 (Clean-heavily polluted).
        1.5) TVOCs don't show what VOCs are present but gives an overview of pollution
    2) IAQ Accuracy ranges from 0-3 and it reflects the current state of background calibration
    3) Equivalent CO₂ (eCO₂): An estimated CO₂ concentration in ppm.
    4) Breath-VOC Equivalent (bVOC): An estimate of VOCs typically caused by human presence.
    5) Compensated Temperature & Humidity: More accurate ambient readings.