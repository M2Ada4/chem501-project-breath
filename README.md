# chem501-project-drinks
Working code to convert an Arduino into a dectector to guess drinks. Run Data reader to produce your CSV file then run the others to get your results.

# Authors
Morgan Adams - Plotting, Graphing, and Guessing Code and Database Acquisition
Thomas Martyn Stephens - Using the BME 4-1 AI Gas Sensor
Oliver Dunlop - Code for Future Website Application

# If you wish to modify this code to run remotely
 You'll need your own arduino_secrets.h file it should look like this:
    #define SECRET_SSID "[]"        // your network SSID (name)
    #define SECRET_PASS "[]"     // your network password (use for WPA, or use as key for WEP)
    #define SECRET_SERVER "xxxxxxxxxxx.cedalo.cloud"

# To run this code
For the Arduino you'll need to have the Arduino_BHY2Host library installed
To run the python scripts you'll need: Matplotlib, pyserial, pandas and NumPy downloaded to your environment


# BSEC Reading meanings
    1) IAQ (Indoor Air Quality) gives a measurement of the relative change in amibent TVOC (Total Volatile Organic Compounds) scaling from 0-500 (Clean-heavily polluted).
        1.5) TVOCs don't show what VOCs are present but gives an overview of how polluted the air is between 0-500
    2) IAQ Accuracy ranges from 0-3 and it reflects the current state of background calibration
    3) Equivalent CO₂ (eCO₂): An estimate of CO₂ concentrated in the air in ppm.
    4) VOC: An estimated of Volatile Organic Compounds concentrated in the air in ppm 
    5) Compensated Temperature & Humidity: More accurate ambient readings.