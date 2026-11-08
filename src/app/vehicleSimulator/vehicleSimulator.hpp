#pragma once

#include <vector>
#include <chrono>
#include <random>


class VehicleSimulator{
    private:
        //Random generation
        std::mt19937 generator;
        std::normal_distribution<double> noise;
        std::uniform_int_distribution<int> ralentiNoise;
        std::uniform_real_distribution<double> simulatedDriver;
        int changeCycles;

        //Traction and transmition system
        double targetAcceleration;
        double acceleration;                // 0 - 100 %
        double speed;                       // 0 - 270 km/h
        double rpm;                         // 700 - 5000 RPM
        double throttle;                    // 0 - 100 %
        double brake;                       // 0 - 100 %
        int gear;                           // current gear
        double kmDriven;                    // 0 - 300 km 
        double instantConsumption;          // 5 - 30 L/s
        double fuelConsumption;             // 0 - 45 L
        double efficiency;                  // L/100km
        const std::vector<double> gearRatios = {0.0, 140.0, 75.0, 40.0, 25.0, 18.0, 150.0}; // N, 1, 2, 3, 4, 5, R

        // Other critical sensors
        double engineTemperature;           // -20 to +110 °C
        double MotorTemperature;            // -20 to +110 °C
        double oilPressure;                 // 2.5 - 4 BAR
        double fuelLevel;                   // 0 - 45 L
        double inverterTemperature;         // -20 to +110 °C
        
        // Battery Junction Box
        double batteryVoltageLV;            // 10.5 - 14.5 V
        bool alternatorFault;               // forces LV out of range

        // High-voltage battery - Battery Management System
        double batteryVoltageHV;            // 42 - 54 V
        double batterySOC;                  // 0 - 100 %
        double batteryTemperatureHV;        // -20 to +110 °C

    public:
        VehicleSimulator(unsigned int seed);

        void update(std::chrono::seconds time);

        double getAcceleration() const;

        double getSpeed() const;

        double getRPM() const;

        double getThrottle() const;

        double getBrake() const;

        double getDistance() const;

        double getFuelConsumption() const;

        double getInstantConsumption() const;

        double getEfficiency() const;

        int getGear() const;

        double getEngineTemperature() const;

        double getElectricMotorTemperature() const;

        double getOilPressure() const;

        double getFuelLevel() const;

        double getGasConsumption() const;

        double getInverterTemperature() const;

        double getBatteryVoltageLV() const;

        double getBatteryVoltageHV() const;

        double getBatterySOC() const;

        double getBatteryTemperature() const;
};