#include "Sensors.h"


void Sensors::init()
{
    proxSensors.initFrontSensor();
    proxSensors.setBrightnessLevels(dist_highResLevels, number_dist_steps);
    lineSensors.initFiveSensors();
}

void Sensors::calibrateLineSensor(Zumo32U4Motors &motors)
{
  // To indicate we are in calibration mode, turn on the yellow LED
  // and print "Line cal" on the display.
  ledYellow(1);
  

  delay(1000);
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
void Sensors::readProximityForward()
{
  proxSensors.read();
  
  proximity_forward = number_dist_steps*2 - (proxSensors.countsFrontWithLeftLeds() + proxSensors.countsFrontWithRightLeds());
}

void Sensors::readDistanceFromLine()
{

  distance_from_line = lineSensors.readLine(lineSensVals) - 2000;
}

bool Sensors::simulateBatteryDrain(int16_t speed, uint32_t timeElapsed)
{
    battery_percent -= (0.00001 + speed * 0.000002 )* timeElapsed; // Simulate battery drain by decreasing the battery percentage
    return battery_percent < 30; // Return true if battery percentage is below 30%    
}