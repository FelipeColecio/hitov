#include <algorithm>
#include <iostream>

#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/vehicleSimulator.hpp"

VehicleSimulator::VehicleSimulator(unsigned int seed):
        //Random generation
        generator(seed), noise(0.0, 1.0), ralentiNoise(-50, 50), simulatedDriver(-100.0,100.0), changeCycles(10), 
        
        //Traction and transmision system
        targetAcceleration(30.0), acceleration(0.0),speed(0.0), rpm(800.0), throttle(0.0), brake(0.0), gear(1),
        kmDriven(0.0), instantConsumption(0.8), fuelConsumption(0.0), efficiency(0.0),

        //Critical sensors
        engineTemperature(25.0), MotorTemperature(25.0), oilPressure(3.0), fuelLevel(40.0), inverterTemperature(25.0), 

        //Battery Junction Box (BJB)
        batteryVoltageLV(12.0), alternatorFault(false), 
        
        //Battery Management System (BMS)
        batteryVoltageHV(48.0), batterySOC(80), batteryTemperatureHV(25.0)
{};

void VehicleSimulator::update(std::chrono::milliseconds time) noexcept{
    
    // Temporary variables for the simulation formulas
    
    float targetSpeed, airFriction, consumption;
    
    // Smooth the acceleration change over a few seconds
    
    if (changeCycles <= 0) {
        targetAcceleration = simulatedDriver(generator);
        std::uniform_int_distribution<int> waitTime(5,25); 
        changeCycles = waitTime(generator);
    }
    changeCycles--;
    
    // Acceleration change
    
    acceleration += (targetAcceleration-acceleration) * 0.03;
    if (acceleration > 2.0) {
        throttle = std::clamp(acceleration, 0.0f, 100.0f);
        brake = 0;
    } else if(acceleration < -2.0){
        throttle = 0;
        brake = std::clamp(std::abs(acceleration), 0.0f, 100.0f);
    }else{
        throttle = 0;
        brake = 0;
    }
    
    // Speed
    
    airFriction = speed * 0.15;
    targetSpeed = (throttle * 2.7) - (brake * 0.08) - airFriction;
    speed += (targetSpeed - speed) * 0.08;
    speed = std::clamp(speed, 0.0f, 270.0f);
    
    // Gearbox
    if(speed == 0){
        gear = 0; //N -> Velocidad ralentí 700 +- 50 rpm
        rpm = 700.0 + (speed * gearRatios[gear]) + (noise(generator) + 1);
    }else if(speed < 25.0) {
        gear = 1;
        rpm = 700.0 + (speed * gearRatios[gear]);
    }else if(speed < 45){
        gear = 2;
        rpm =  700 + (speed * gearRatios[gear]);
    }else if (speed < 75 ) {
        gear = 3;
        rpm =  700 + (speed * gearRatios[gear]);
    }else if (speed < 105) {
        gear = 4;
        rpm =  1500 + (speed * gearRatios[gear]);
    }else if (speed > 104) {
        gear = 5;
        rpm =  1500 + (speed * gearRatios[gear]);
    }
    rpm = std::clamp(rpm, 600.0f, 7000.0f);
    
    // Fuel consumption
    
    if (speed > 0 && brake > 10.0 && rpm > 1100.0) {
        consumption = 0.0; 
    } 
    else if (throttle < 2.0) {
        consumption = 0.8; 
    } 
    else {
        consumption = 0.5 + (rpm * 0.001) + (throttle * 0.004);
    }
    float kmStep = (speed / 3600) * (time.count()/1000);
    float litersUsed = consumption * 0.0004 * (time.count()/1000);   // ~7 L/100km at cruising speed
    kmDriven += kmStep;
    fuelConsumption += litersUsed;
    efficiency = kmDriven > 0.1 ? (fuelConsumption / kmDriven) * 100 : 0.0;
    efficiency = std::clamp(efficiency, 0.0f, 35.0f);
    instantConsumption = kmStep > 0.0 ? (litersUsed / kmStep) * 100 : 0.0;   // L/100km in this step
    instantConsumption = std::clamp(instantConsumption, 0.0f, 30.0f);
    fuelLevel -= litersUsed;
    fuelLevel = std::clamp(fuelLevel, 0.0f, 45.0f);

    // Other critical variables

    oilPressure = 2.7 + ((rpm - 800.0) * 0.00025) + (noise(generator) * 0.02);
    engineTemperature += ((75.0 + (rpm) * 0.002 + noise(generator)) - engineTemperature) * 0.05 + noise(generator);
    MotorTemperature += ((70.0 + (rpm) * 0.002 + noise(generator)) - MotorTemperature) * 0.03 + noise(generator);
    inverterTemperature += ((80.0 + (rpm) * 0.002 + noise(generator)) - inverterTemperature) * 0.08 + noise(generator);
    
    // High- and low-voltage battery voltages
    
    // Rare alternator failure: the 12V voltage drops out of range and stays there
    std::bernoulli_distribution alternatorFailure(0.002);
    if (!alternatorFault && alternatorFailure(generator)) {
        alternatorFault = true;
    }
    batteryVoltageLV = (alternatorFault ? 9.5 : 13.0) + noise(generator) * 0.05;
    batteryVoltageHV += (((brake * 0.98) - (throttle * 0.05)) - batteryVoltageHV) * 0.0008 + noise(generator) * 0.00005 + rpm * 0.000003;
    batteryVoltageHV = std::clamp(batteryVoltageHV, 42.0f, 54.0f);
    batterySOC += (((brake * 0.98) - (throttle * 0.0005) + (batteryVoltageHV * 0.05)) - batterySOC) * 0.008 + noise(generator) * 0.05 + rpm * 0.000006;
    batterySOC = std::clamp(batterySOC, 0.0f, 100.0f);
    if (brake > 10.0 && speed > 20.0) {
        batteryTemperatureHV += ((40 + (batteryVoltageHV * 0.02) + (batterySOC * 0.03))-batteryTemperatureHV) * 0.08 + noise(generator) * 0.05;
    } else if(throttle > 10){
        batteryTemperatureHV += ((40 + (batteryVoltageHV * 0.02) + (batterySOC * 0.03))-batteryTemperatureHV) * 0.08 + acceleration * 0.05 + noise(generator) * 0.05;
    }else{
        batteryTemperatureHV += ((40 + (batteryVoltageHV * 0.02) + (batterySOC * 0.03))-batteryTemperatureHV) * 0.08 - noise(generator) * 0.5; 
    }
    batteryTemperatureHV = std::clamp(batteryTemperatureHV, -20.0f, 60.0f);
}

float VehicleSimulator::getAcceleration() const noexcept{ return acceleration; }

float VehicleSimulator::getSpeed() const noexcept{ return speed; }

float VehicleSimulator::getRPM() const noexcept{ return rpm; }

float VehicleSimulator::getThrottle() const noexcept{ return  throttle; }

float VehicleSimulator::getBrake() const noexcept{ return brake; }

int VehicleSimulator::getGear() const noexcept{ return gear; }

float VehicleSimulator::getEngineTemperature() const noexcept{ return engineTemperature; }

float VehicleSimulator::getElectricMotorTemperature() const noexcept{ return MotorTemperature; }

float VehicleSimulator::getOilPressure() const noexcept{ return oilPressure; }

float VehicleSimulator::getFuelLevel() const noexcept{ return fuelLevel; }

float VehicleSimulator::getGasConsumption() const noexcept{ return fuelConsumption; }

float VehicleSimulator::getFuelConsumption() const noexcept{ return fuelConsumption; }

float VehicleSimulator::getInstantConsumption() const noexcept{ return instantConsumption; }

float VehicleSimulator::getInverterTemperature() const noexcept{ return inverterTemperature; }

float VehicleSimulator::getBatteryVoltageLV() const noexcept{ return batteryVoltageLV; }

float VehicleSimulator::getBatteryVoltageHV() const noexcept{ return batteryVoltageHV; }

float VehicleSimulator::getBatterySOC() const noexcept{ return batterySOC; }

float VehicleSimulator::getBatteryTemperature() const noexcept{ return batteryTemperatureHV; }

float VehicleSimulator::getDistance() const noexcept{ return kmDriven; }

float VehicleSimulator::getEfficiency() const noexcept{ return efficiency; }

[[nodiscard]] std::vector<float> VehicleSimulator::getSensors() const noexcept{
    return {getSpeed(), getRPM(), getThrottle(), getBrake(), (float)getGear(), getEngineTemperature(), 
        getElectricMotorTemperature(), getOilPressure(), getFuelLevel(), getFuelConsumption(),
        getInstantConsumption(), getInverterTemperature(), getBatteryVoltageLV(), getBatteryVoltageHV(),
        getBatterySOC(), getBatteryTemperature()};
}