#include "main.h"


runningState current_state = runningState::STOPPED;



void setup() {
  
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
 

}

void stop() // Temp sensor
{
  
}

void charge()
{

}

void calibrateLineSensor()
{

}
