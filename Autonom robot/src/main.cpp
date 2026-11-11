#include "main.h"


runningState current_state = runningState::STOPPED;


void setup() {
  sensors.init();

  btnA.waitForButton();
  sensors.calibrateLineSensor(motors);
}

void loop() {

  /*if(sensors.simulateBatteryDrain()){
    Serial.println("Battery low! Switching to CHARGING state.");
  }*/
  sensors.readProximityForward();

  if (sensors.proximity_forward < 4) 
  {
    current_state = runningState::STOPPED;
  } 
  else 
  {
    current_state = runningState::DRIVING;
  }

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
  motors.setSpeeds(0, 0);
  display.clear();
  display.gotoXY(0, 0);
  display.print("Hindrance!");
}

void charge()
{

}


