#include "main.h"


runningState current_state = runningState::STOPPED;
Sensors sensors;
Zumo32U4Motors motors;

void setup() {
  sensors.init();
  sensors.calibrateLineSensor(motors);
}

void loop() {

  /*if(sensors.simulateBatteryDrain()){
    Serial.println("Battery low! Switching to CHARGING state.");
  }*/

  switch (current_state)
  {
    case runningState::DRIVING:
      drive();
      break;
    case runningState::STOPPED:
      stop();
      break;
    case runningState::CHARGING:
      charge();
      break;
    case runningState::CALIBRATING:
      calibrateLineSensor();
      break;
  }
}

void drive() // HC-SR04 distance sensor
{
 
  
  if(sensors.simulateBatteryDrain()) {
    current_state = runningState::CHARGING;
  }
}

void stop() // Temp sensor
{
  
}

void charge()
{

}


