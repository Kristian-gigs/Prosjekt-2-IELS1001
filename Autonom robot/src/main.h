#include <Arduino.h>
#include <Zumo32U4.h>
#include "Motor.h"
#include "Sensors.h"
#include "Auxiliary.cpp"

enum class runningState { DRIVING, STOPPED, CHARGING, CALIBRATING };
inline runningState current_state = runningState::STOPPED;

FastIntegerEMA distanceFilter; // Exponential moving average object. Used for RAM efficiency.

void drive();
void stop();
void charge();
void calibrateLineSensor();
