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
  int16_t speedDifference = (max_speed/100)/3*(sensors.distance_from_line / 2 + 20 * (sensors.distance_from_line - sensors.last_distance_from_line));

  sensors.last_distance_from_line = sensors.distance_from_line;

  int16_t leftSpeed = (int16_t)max_speed + speedDifference;
  int16_t rightSpeed = (int16_t)max_speed - speedDifference;

  leftSpeed = constrain(leftSpeed, 0, (int16_t)max_speed);
  rightSpeed = constrain(rightSpeed, 0, (int16_t)max_speed);
  rightSpeed *= sensors.proximity_forward;
  leftSpeed *= sensors.proximity_forward;
  rightSpeed /= sensors.number_dist_steps*2;
  leftSpeed /= sensors.number_dist_steps*2;

  motors.setSpeeds(leftSpeed, rightSpeed);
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


