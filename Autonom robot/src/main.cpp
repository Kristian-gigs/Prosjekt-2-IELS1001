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
  int16_t speedDifference = sensors.distance_from_line / 2 + 20 * (sensors.distance_from_line - sensors.last_distance_from_line);
  sensors.last_distance_from_line = sensors.distance_from_line;

  int16_t leftSpeed_relative = (int16_t)max_speed + speedDifference;
  int16_t rightSpeed_relative = (int16_t)max_speed - speedDifference;
  leftSpeed_relative = constrain(leftSpeed_relative, 0, (int16_t)max_speed);
  rightSpeed_relative = constrain(rightSpeed_relative, 0, (int16_t)max_speed);

  double speedRelation = leftSpeed_relative/rightSpeed_relative;
  int leftSpeed = 
  motors.setSpeeds(400*sensors.proximity_forward/sensors.number_dist_steps, (400)*sensors.proximity_forward/sensors.number_dist_steps);
  if(sensors.simulateBatteryDrain()) {
    current_state = runningState::CHARGING;
  }
}

void stop() // Vehicle is stopped
{
  motors.setSpeeds(0, 0);
  display.clear();
  display.gotoXY(0, 0);
  display.print("Hindrance!");
}

void charge()
{

}


