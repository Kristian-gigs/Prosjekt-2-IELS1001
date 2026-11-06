#include "main.h"
#include "Sensors.h"


runningState current_state = runningState::STOPPED;
Sensors sensors;
Zumo32U4Motors motors;

void setup() {
  sensors.init();
  sensors.calibrateLineSensor(motors);
}

void loop() {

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
 
  
  sensors.simulateBatteryDrain();
}

void stop() // Temp sensor
{
  
}

void charge()
{

}


