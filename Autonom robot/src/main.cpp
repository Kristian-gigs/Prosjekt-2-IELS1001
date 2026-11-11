#include "main.h"


runningState current_state = runningState::STOPPED;


void setup() {
  sensors.init();

  btnA.waitForButton();
  sensors.calibrateLineSensor(motors);
}

void loop() {

  sensors.readProximityForward();
  sensors.readDistanceFromLine();

  Serial.println("Proximity Forward: " + String(sensors.proximity_forward) + ", Distance from Line: " + String(sensors.distance_from_line) + ", Battery Percent: " + String(sensors.battery_percent));
  if (sensors.proximity_forward <= 4) 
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
  setSpeed();
  int16_t speedDifference = sensors.distance_from_line / 4 + 6 * (sensors.distance_from_line - sensors.last_distance_from_line);


  double speed_relation = static_cast<double>(sensors.distance_from_line)/static_cast<double>(2000) + static_cast<double>(sensors.last_distance_from_line)/static_cast<double>(2000);

  int leftspeed = global_speed + global_speed*speed_relation;
  int rightspeed = global_speed - global_speed*speed_relation;
  leftspeed = constrain(leftspeed, 0, 400);
  rightspeed = constrain(rightspeed, 0, 400);
  motors.setSpeeds(leftspeed, rightspeed);
  
  sensors.last_distance_from_line = sensors.distance_from_line;

  if(sensors.simulateBatteryDrain(0)) {
    current_state = runningState::CHARGING;
  }
}

void setSpeed()
{
  global_speed = (max_speed/sensors.number_dist_steps)*sensors.proximity_forward;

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


