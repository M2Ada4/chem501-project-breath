//Included libaries
#include "Arduino_BHY2Host.h"

// Define sensors used
Sensor temperature(SENSOR_ID_TEMP);
SensorBSEC bsec (SENSOR_ID_BSEC);

// Tells the Arduino what numbers are going exist
unsigned long timeValue = 0;
float temperatureValue = 0;

void setup(){
  // Reads from the serial port and turns on the sensors
  Serial.begin(115200);

  unsigned long startWait = millis();
  while (!Serial && (millis() - startWait < 3000)) {
    ;
  }
  BHY2Host.begin();
  temperature.begin();
  bsec.begin();
} 

void loop(){
  static auto lastCheck= millis();
  BHY2Host.update();

  // Checks sensors values every second and prints results in rows in a 'name': format 
  if (millis() - lastCheck >= 1000) {
    lastCheck = millis();
    Serial.println(String("temperature: ") + String(int(temperature.value())));
    Serial.println(String("iaq: ") + String(bsec.iaq()));
    Serial.println(String("iaq_s: ") + String(bsec.iaq_s()));
    Serial.println(String("b_voc_eq: ") + String(bsec.b_voc_eq()));
    Serial.println(String("carbondioxide_eq: ") + String(bsec.co2_eq()));
    Serial.println(String("accuracy: ") + String(bsec.accuracy()));
    Serial.println(String("comp_t: ") + String(bsec.comp_t()));
    Serial.println(String("comp_h: ") + String(bsec.comp_h()));
    Serial.println(String("comp_g: ") + String(bsec.comp_g()));
  }
}