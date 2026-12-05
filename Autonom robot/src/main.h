#pragma once
#include <Arduino.h>
#include <Zumo32U4.h>
#include <PololuOLED.h>
#include "Sensors.h"

// For using the serial when screen is missing, so that the display object prints to serial instead. // Prototyping
class Display {
  public:
    void init();

    void println(String str);
    void clear();
    void gotoXY(int x, int y);
};

enum class runningState { DRIVING, STOPPED, CHARGING};

// Object initializations
FastIntegerEMA distanceFilter; // Exponential moving average object. Used for RAM efficiency.
Zumo32U4ButtonA btnA; // Btn for start and stop.
Zumo32U4ButtonB btnB; // Switch info on screen.
Sensors sensors;
Zumo32U4Motors motors;
// PololuSH1106 display(1, 30, 0, 17, 13); // Out of commision due to lack of display
Display display;

// PID vars
short lineError;
short lastLineError;
int32_t accumLineError = 0;
short accumLineErrorCount = 0;
uint32_t lastLineErrorMillis = 0;

// Time vars
uint32_t lastBatteryCheck;
uint32_t lastBatteryChargeTime;
uint32_t lastStopIterationMillis;
uint32_t stopStartTime = 0; // For manualstop

short max_speed = 350;
short global_speed = 0;

bool manualStop = false; // Bool for manualstop state
bool showSpeed = true;

// Function declarations
void drive();
void setSpeed();
void stop();
void charge();
