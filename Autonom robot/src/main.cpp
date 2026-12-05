#include "main.h"


runningState current_state = runningState::STOPPED; // For choosing which state the car should be in based on sensor/user inputs.


void setup() {
  sensors.init();
  display.init();

  btnA.waitForButton();
  sensors.calibrateLineSensor(motors);
  lastBatteryCheck = millis();
}

void loop() {

  sensors.readProximityForward(); // Read prox to objects in front for collission prevention and speed regulation.
  sensors.readDistanceFromLine(); // Read position in relation to target path on the floor.

  if (btnB.getSingleDebouncedPress())
  {
    showSpeed = !showSpeed;
  }

  if (btnA.getSingleDebouncedPress()) // Flips the state of manualStop if button A was pressed.
  {
    manualStop = !manualStop;

    if(!manualStop) // Waits for release when car is let free from manualStop. Prevents the car from driving while user is pressing the button. Safety reasons. Also small delay for user to remove fingers.
    {
      btnA.waitForRelease();
      sensors.buzzer.playFrequency(400, 1000, 15);
      delay(1000);
    }
    else // Gets the time when the car stopped driving for the displaying of stopped time.
    {
      stopStartTime = millis();
    }
  }

  Serial.println("Proximity Forward: " + String(sensors.proximity_forward) + ", Distance from Line: "  + String(sensors.distance_from_line) + ", Battery Percent: " + String(sensors.battery_percent)); // Debug
  
  if (current_state == runningState::DRIVING || current_state == runningState::STOPPED)
  {
    if (sensors.proximity_forward <= 4 || manualStop) // Chooses stopped case if collision imminent. Also stops if manualStop = true. Otherwise continues as ordinary.
    {
      current_state = runningState::STOPPED;
      lastStopIterationMillis = millis();
      stopStartTime = millis();
    } 
    else
    {
      current_state = runningState::DRIVING;
    }
  }

  // Switch statement with case functions for readability and easy prototyping.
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

void drive() // Case when the vehicle is free to drive.
{
  setSpeed(); // Set the global speed of motors based on distance from objects in front.

  // The if statement below turns the car by 180 degrees if the line is not present, assuming that this means the car has reached the end of the line.
  if (sensors.lineSensVals[0] < 5 && sensors.lineSensVals[1] < 5 && sensors.lineSensVals[2] < 5 && sensors.lineSensVals[3] < 5 && sensors.lineSensVals[4] < 5)
  {
    motors.setSpeeds(-200, 200);
    delay(710);
    motors.setSpeeds(0, 0);
  }

  // This module below is a PID regulator to try and regulate the motors based on the line posistion. Goal is to be as on the line as possible.
  // The motor_l and motor_r relationship regulates the turning angle which again controlls the rate of change of lineposition.
  // In the PID regulator we use the ProportionalLineError, Accumulated line error and rate of change of line error
  // to determine what input to give the motors.
  accumLineErrorCount += 1;
  
  uint32_t lineErrorMillis = millis();
  lineError = sensors.distance_from_line;
  int dError = (float)(lineError-lastLineError)/(float)(lineErrorMillis - lastLineErrorMillis);
  if (accumLineErrorCount > 50)
  {
    accumLineError = 0;
    accumLineErrorCount = 0;
  }

  accumLineError += sensors.distance_from_line*(lineErrorMillis - lastLineErrorMillis);



  //Serial.println("Dette trekkes fra batteri: " + String(global_speed * x * 0.000002) + "fordi; speed: " + String(global_speed) + ", time elapsed: " + String(x) + ", battery percent: " + String(sensors.battery_percent)); // Debug
  //Serial.println("speed: " + String(global_speed) + ", time elapsed: " + String(x) + ", battery percent: " + String(sensors.battery_percent)); // Debug

  if (millis()-lastBatteryCheck > 1000)
  {
    if(sensors.simulateBatteryDrain(global_speed, millis() - lastBatteryCheck)) // If battery is below 30% or simulated battery drain returns true, switch to charging state.{
    {  
    lastBatteryChargeTime = millis();
      Serial.println("Battery low, switching to charging state. Battery percent: " + String(sensors.battery_percent)); // Debug
      current_state = runningState::CHARGING;
    }
    lastBatteryCheck = millis();
  }

  lastLineErrorMillis = lineErrorMillis;
  lastLineError = lineError;


  int correction = (static_cast<float>(global_speed)/static_cast<float>(max_speed))*(lineError/3 + accumLineError*0.00001 + 20*dError);
  int left_speed = constrain(global_speed + correction, 0, 400);
  int right_speed = constrain(global_speed - correction, 0, 400);
  motors.setSpeeds(left_speed, right_speed);

  display.clear();
  display.gotoXY(0,0);
  if (showSpeed)
  {
    display.println("Speed: " + String(global_speed));
  }
  else
  {
    display.println("Battery: " + String(sensors.battery_percent));
  }
  
}

void setSpeed() // Sets the global speed based on the distance from objects in front.
{
  global_speed = (max_speed/(2*sensors.number_dist_steps))*sensors.proximity_forward;
  //Serial.println("max speed: " + String(max_speed) + "number_dist_steps: " + String(sensors.number_dist_steps) + "Proximity_forward: " + String(sensors.proximity_forward)); // Debug

}

void stop() // Vehicle is stopped
{
  motors.setSpeeds(0, 0);
  global_speed = 0;

  sensors.simulateBatteryDrain(0, millis() - lastBatteryCheck); // Simulate battery drain while stopped. This is to simulate the fact that the vehicle is still using power while stopped, but not as much as when driving.
  lastBatteryCheck = millis();
  display.clear();
  display.gotoXY(0, 0);

  if (manualStop) // Calculates and prints stopped time if vehicle was manually stopped.
  {
    float stoppedTime = (millis() - stopStartTime)*0.001;
    display.println("Stopped:" + String(stoppedTime));
  }
  else
  {
    display.println("Hindrance!");
  }

  lastStopIterationMillis = millis();
}

void charge() // Simulates a charging state for the vehicle
{
  display.println("Charging: " + String(sensors.battery_percent)); // Print battery during charging to display.
  motors.setSpeeds(0,0);

  sensors.battery_percent += (millis() - lastBatteryChargeTime)*0.01; // Simulate battery charging
  if(sensors.battery_percent >= 85) {
    sensors.battery_percent = 85; // Cap battery percentage at 85%
    current_state = runningState::DRIVING; // Switch back to driving state
  }
  lastBatteryChargeTime = millis();
}

// Wrapper for Serial. Used because of lack of display for Zumo vehicle.
  void Display::init(){
    Serial.begin(9600);
  }

  void Display::println(String str)
  {
    Serial.println(str);
  }

  void Display::clear()
  {}

  void Display::gotoXY(int x, int y)
  {}