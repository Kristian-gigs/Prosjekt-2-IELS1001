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

void Sensors::simulateBatteryDrain()
{
}
