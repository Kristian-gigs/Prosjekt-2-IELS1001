#include "main.h"


runningState current_state = runningState::STOPPED;


void setup() {
  sensors.init();

  btnA.waitForButton();
  sensors.calibrateLineSensor(motors);
}

void loop() {

  sensors.readProximityForward();

  Serial.println("Proximity Forward: " + String(sensors.proximity_forward) + ", Distance from Line: " + String(sensors.distance_from_line) + ", Battery Percent: " + String(sensors.battery_percent));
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

<<<<<<< HEAD
  leftSpeed = constrain(leftSpeed, 0, (int16_t)max_speed);
  rightSpeed = constrain(rightSpeed, 0, (int16_t)max_speed);
  rightSpeed *= sensors.proximity_forward;
  leftSpeed *= sensors.proximity_forward;
  rightSpeed /= sensors.number_dist_steps*2;
  leftSpeed /= sensors.number_dist_steps*2;

  motors.setSpeeds(leftSpeed, rightSpeed);
  int16_t avrgSpeed = (leftSpeed + rightSpeed) / 2;
  Serial.println("Average Speed: " + String(avrgSpeed) + ", Battery Percent: " + String(sensors.battery_percent));
  if(sensors.simulateBatteryDrain(avrgSpeed)) {
=======
  double speedRelation = leftSpeed_relative/rightSpeed_relative;
  int leftSpeed = 
  motors.setSpeeds(400*sensors.proximity_forward/sensors.number_dist_steps, (400)*sensors.proximity_forward/sensors.number_dist_steps);
  if(sensors.simulateBatteryDrain()) {
>>>>>>> a4ae2ba0de7b3146bf4c019f04ccf46697d8c195
    current_state = runningState::CHARGING;
  }
}

void stop() // Vehicle is stopped
{
  motors.setSpeeds(0, 0);
  sensors.battery_percent -= 0.05; //simulate low battery drain
  display.clear();
  display.gotoXY(0, 0);
  display.print("Hindrance!");
}

void charge()
{
  sensors.battery_percent += 0.1; // Simulate battery charging
  if(sensors.battery_percent >= 100) {
    sensors.battery_percent = 100; // Cap battery percentage at 100%
    current_state = runningState::DRIVING; // Switch back to driving state
  }
}


