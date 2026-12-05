#include "Sensors.h"


void Sensors::init() // Func to add in init() part of the main code. Initialises all neccessary pins and sensor requirements before use.
{
    proxSensors.initFrontSensor();
    proxSensors.setBrightnessLevels(dist_highResLevels, number_dist_steps);
    lineSensors.initFiveSensors();
}

void Sensors::calibrateLineSensor(Zumo32U4Motors &motors) // Calibrate line sensors by getting highest and lowest values from the sensors while the vehicle rotates above the line.
{
  // To indicate we are in calibration mode, turn on the yellow LED
  // and print "Line cal" on the display. Play sound to notify handler and bystanders that the vehicle will move.
  ledYellow(1);
  buzzer.playFrequency(400, 1000, 15);
  delay(1000); // Safety delay to allow handler to remove hands from the vehicle before it starts moving.


  for(uint16_t i = 0; i < 480; i++)
  {
    if (i > 120 && i <= 360)
    {
      motors.setSpeeds(-100, 100);
    }
    else
    {
      motors.setSpeeds(100, -100);
    }

    lineSensors.calibrate();
  }
  motors.setSpeeds(0, 0);

  ledYellow(0);
}
void Sensors::readProximityForward() // Reads distance from objects in front. Used for collision prevention and stable cruise speed behind other vehicles. Unstable cruise speed, and tendence to hit objects. All due to poor sensors
{                                    // on prototyping platform.
  proxSensors.read();
  
  proximity_forward = number_dist_steps*2 - (proxSensors.countsFrontWithLeftLeds() + proxSensors.countsFrontWithRightLeds());
}

void Sensors::readDistanceFromLine() // Reads the vehicles distance from target follow-line.
{

  distance_from_line = lineSensors.readLine(lineSensVals) - 2000;
}

bool Sensors::simulateBatteryDrain(int16_t speed, uint32_t timeElapsed) // Func for battery drain sim for ease of testing of charging.
{
    battery_percent -= (0.00001 + speed * 0.000002 )* timeElapsed; // Simulate battery drain by decreasing the battery percentage
    return battery_percent < 30; // Return true if battery percentage is below 30%    
}