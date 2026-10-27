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
