#pragma once

#include <vector>
#include <chrono>
#include <random>


class VehicleSimulator{
    private:
        //Random generation
        std::mt19937 generator;
        std::normal_distribution<float> noise;
        std::uniform_int_distribution<int> ralentiNoise;
        std::uniform_real_distribution<float> simulatedDriver;
        int changeCycles;

        //Traction and transmition system
        float targetAcceleration;
        float acceleration;                // 0 - 100 %
        float speed;                       // 0 - 270 km/h
        float rpm;                         // 700 - 5000 RPM
        float throttle;                    // 0 - 100 %
        float brake;                       // 0 - 100 %
        int gear;                           // current gear
        float kmDriven;                    // 0 - 300 km 
        float instantConsumption;          // 5 - 30 L/s
        float fuelConsumption;             // 0 - 45 L
        float efficiency;                  // L/100km
        const std::vector<float> gearRatios = {0.0, 140.0, 75.0, 40.0, 25.0, 18.0, 150.0}; // N, 1, 2, 3, 4, 5, R

        // Other critical sensors
        float engineTemperature;           // -20 to +110 °C
        float MotorTemperature;            // -20 to +110 °C
        float oilPressure;                 // 2.5 - 4 BAR
        float fuelLevel;                   // 0 - 45 L
        float inverterTemperature;         // -20 to +110 °C
        
        // Battery Junction Box
        float batteryVoltageLV;            // 10.5 - 14.5 V
        bool alternatorFault;               // forces LV out of range

        // High-voltage battery - Battery Management System
        float batteryVoltageHV;            // 42 - 54 V
        float batterySOC;                  // 0 - 100 %
        float batteryTemperatureHV;        // -20 to +110 °C

    public:
        VehicleSimulator(unsigned int seed);

        void update(std::chrono::milliseconds time) noexcept;

        [[nodiscard]] float getAcceleration() const noexcept;

        [[nodiscard]] float getSpeed() const noexcept;

        [[nodiscard]] float getRPM() const noexcept;

        [[nodiscard]] float getThrottle() const noexcept;

        [[nodiscard]] float getBrake() const noexcept;

        [[nodiscard]] float getDistance() const noexcept;

        [[nodiscard]] float getFuelConsumption() const noexcept;

        [[nodiscard]] float getInstantConsumption() const noexcept;

        [[nodiscard]] float getEfficiency() const noexcept;

        [[nodiscard]] int getGear() const noexcept;

        [[nodiscard]] float getEngineTemperature() const noexcept;

        [[nodiscard]] float getElectricMotorTemperature() const noexcept;

        [[nodiscard]] float getOilPressure() const noexcept;

        [[nodiscard]] float getFuelLevel() const noexcept;

        [[nodiscard]] float getGasConsumption() const noexcept;

        [[nodiscard]] float getInverterTemperature() const noexcept;

        [[nodiscard]] float getBatteryVoltageLV() const noexcept;

        [[nodiscard]] float getBatteryVoltageHV() const noexcept;

        [[nodiscard]] float getBatterySOC() const noexcept;

        [[nodiscard]] float getBatteryTemperature() const noexcept;
        
        [[nodiscard]] std::vector<float> getSensors() const noexcept; 
};