#include "Sensors.h"

void Sensors::simulateBatteryDrain()
{
    battery_percent -= 0.1; // Simulate battery drain by decreasing the battery percentage
    if (battery_percent < 30.0) {
        //Robot set to CHARGING
        Serial.println("Battery low! Switching to CHARGING state.");
        chargingState();
    }

}

void chargingState() {
    current_state = runningState::CHARGING;
}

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
  for(uint16_t i = 0; i < 350; i++)
  {
    if (i > 90 && i <= 250)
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
}

void Sensors::readDistanceFromLine()
{
}

void Sensors::simulateBatteryDrain()
{
}
