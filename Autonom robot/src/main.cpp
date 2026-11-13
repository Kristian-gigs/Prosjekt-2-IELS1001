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
  setSpeed(); // Set the global speed of motors based on distance from objects in front.

  // This module below is a PID regulator to try and regulate the motors based on the line posistion.
  // The motor_l and motor_r relationship regulates the turning angle which again controlls the rate of change of lineposition.
  // In the PID regulator we use the ProportionalLineError, Accumulated line error and rate of change of line error
  // to determine what input to give the motors.
  accumLineErrorCount += 1;
  
  uint32_t lineErrorMicros = micros();
  lineError = sensors.distance_from_line;
  int dError = (float)(lineError-lastLineError)/(float)(lineErrorMicros - lastLineErrorMicros);
  if (accumLineErrorCount > 50)
  {
    accumLineError = 0;
    accumLineErrorCount = 0;
  }

  accumLineError += sensors.distance_from_line*(lineErrorMicros - lastLineErrorMicros);

  lastLineErrorMicros = lineErrorMicros;
  lastLineError = lineError;
  int a = 1;
  int b = 1;
  int c = 1;


  int correction = global_speed*(a*lineError + b*accumLineError + c*dError);

  motors.setSpeeds(global_speed + correction, global_speed - correction);
  // double speed_relation = (static_cast<double>(sensors.distance_from_line)/static_cast<double>(2000))*(static_cast<double>(sensors.last_distance_from_line)/static_cast<double>(2000))*6;

  // int leftspeed = global_speed + global_speed*speed_relation;
  // int rightspeed = global_speed - global_speed*speed_relation;
  // leftspeed = constrain(leftspeed, 0, global_speed);
  // rightspeed = constrain(rightspeed, 0, global_speed);
  // motors.setSpeeds(leftspeed, rightspeed);

  // sensors.last_distance_from_line = sensors.distance_from_line;

  if(sensors.simulateBatteryDrain(global_speed)) {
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

