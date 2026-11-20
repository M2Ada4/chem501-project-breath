//Included libaries
#include "Arduino_BHY2Host.h"

// Define sensor names
Sensor temperature(SENSOR_ID_TEMP);
Sensor pressure(SENSOR_ID_BARO);
Sensor gas (SENSOR_ID_GAS);
SensorBSEC bsec (SENSOR_ID_BSEC);

// Tell the Arduino what numbers are going exist
unsigned long timeValue = 0;
float temperatureValue = 0;
float pressureValue = 0;
float gasValue = 0;

// Read the current time
unsigned long startTime = millis() / 1000 ;

void setup(){
  // Read from serial port, turn on the sensors
  Serial.begin(115200);

  while (!Serial) {
    ;
  }
  BHY2Host.begin();
  temperature.begin();
  pressure.begin();
  gas.begin();
  bsec.begin();
}

void loop(){
  static auto lastCheck= millis();
  BHY2Host.update();

  // Check sensor values every second  
  if (millis() - lastCheck >= 1000) {
    lastCheck = millis();
    Serial.println(String("temperature: ") + String(int(temperature.value())));
    Serial.println(String("pressure: ") + pressure.toString());
    Serial.println(String("gas: ") + String(gas.value()));
    Serial.println(String("BSEC info: ") + bsec.toString());
  }
}