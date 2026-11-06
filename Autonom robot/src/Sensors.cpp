#include <Zumo32U4.h>
#include "Sensors.h"


void Sensors::init()
{
    proxSensors.initFrontSensor();
    proxSensors.setBrightnessLevels(dist_highResLevels, number_dist_steps);
    lineSensors.initFiveSensors();
}

void Sensors::readProximityForward()
{
}

void Sensors::readDistanceFromLine()
{
}

bool Sensors::simulateBatteryDrain()
{
    battery_percent -= 0.1; // Simulate battery drain by decreasing the battery percentage
    return battery_percent < 30; // Return true if battery percentage is below 30%    
}