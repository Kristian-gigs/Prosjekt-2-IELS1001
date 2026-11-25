#pragma once
#include <Arduino.h>
#include <Zumo32U4.h>


class FastIntegerEMA {
private:
    long emaValue;
    bool isInitialized;
    const int shiftFactor = 3; // 2^3 = 8. Equivalent to a period of roughly 15.

public:
    FastIntegerEMA() : emaValue(0), isInitialized(false) {}

    long next(int newValue) {
        if (!isInitialized) {
            // Scale up to preserve precision during integer division
            emaValue = (long)newValue << shiftFactor; 
            isInitialized = true;
            return newValue;
        }

        // EMA formula optimized for bitwise operations
        // emaValue stays scaled up internally
        emaValue = emaValue + (newValue - (emaValue >> shiftFactor));
        
        // Return the rounded, scaled-down result
        return (emaValue + (1 << (shiftFactor - 1))) >> shiftFactor; 
    }
};

class Sensors {
    public:
    short proximity_forward = 0;
    short distance_from_line = 0;
    short last_distance_from_line = 0;
    float battery_percent = 100.0;
    uint32_t lastBatteryUpdate = 0;
    unsigned int lineSensVals[5] = {0,0,0,0,0};
    
    int number_dist_steps = 16;
    uint16_t dist_highResLevels[16] = {4, 5, 6, 8, 10, 12, 16, 20, 25, 31, 39, 48, 61, 76, 96, 120};
    Zumo32U4ProximitySensors proxSensors;
    Zumo32U4LineSensors lineSensors;
    Zumo32U4Buzzer buzzer;

    public:
        void init();
        void calibrateLineSensor(Zumo32U4Motors &motors);
        void readProximityForward();
        void readDistanceFromLine();
        bool simulateBatteryDrain(int16_t speed, uint32_t timeElapsed);
};