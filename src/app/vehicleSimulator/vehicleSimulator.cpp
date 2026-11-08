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

void VehicleSimulator::update(std::chrono::seconds time) {
    
    // Temporary variables for the simulation formulas
    
    double targetSpeed, airFriction, consumption;
    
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
        throttle = std::clamp(acceleration, 0.0, 100.0);
        brake = 0;
    } else if(acceleration < -2.0){
        throttle = 0;
        brake = std::clamp(std::abs(acceleration), 0.0, 100.0);
    }else{
        throttle = 0;
        brake = 0;
    }
    
    // Speed
    
    airFriction = speed * 0.15;
    targetSpeed = (throttle * 2.7) - (brake * 0.08) - airFriction;
    speed += (targetSpeed - speed) * 0.08;
    speed = std::clamp(speed, 0.0, 270.0);
    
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
    rpm = std::clamp(rpm, 600.0, 7000.0);
    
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
    double kmStep = (speed / 3600) * time.count();
    double litersUsed = consumption * 0.0004 * time.count();   // ~7 L/100km at cruising speed
    kmDriven += kmStep;
    fuelConsumption += litersUsed;
    efficiency = kmDriven > 0.1 ? (fuelConsumption / kmDriven) * 100 : 0.0;
    efficiency = std::clamp(efficiency, 0.0, 35.0);
    instantConsumption = kmStep > 0.0 ? (litersUsed / kmStep) * 100 : 0.0;   // L/100km in this step
    instantConsumption = std::clamp(instantConsumption, 0.0, 30.0);
    fuelLevel -= litersUsed;
    fuelLevel = std::clamp(fuelLevel, 0.0, 45.0);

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
    batteryVoltageHV = std::clamp(batteryVoltageHV, 42.0, 54.0);
    batterySOC += (((brake * 0.98) - (throttle * 0.0005) + (batteryVoltageHV * 0.05)) - batterySOC) * 0.008 + noise(generator) * 0.05 + rpm * 0.000006;
    batterySOC = std::clamp(batterySOC, 0.0, 100.0);
    if (brake > 10.0 && speed > 20.0) {
        batteryTemperatureHV += ((40 + (batteryVoltageHV * 0.02) + (batterySOC * 0.03))-batteryTemperatureHV) * 0.08 + noise(generator) * 0.05;
    } else if(throttle > 10){
        batteryTemperatureHV += ((40 + (batteryVoltageHV * 0.02) + (batterySOC * 0.03))-batteryTemperatureHV) * 0.08 + acceleration * 0.05 + noise(generator) * 0.05;
    }else{
        batteryTemperatureHV += ((40 + (batteryVoltageHV * 0.02) + (batterySOC * 0.03))-batteryTemperatureHV) * 0.08 - noise(generator) * 0.5; 
    }
    batteryTemperatureHV = std::clamp(batteryTemperatureHV, -20.0, 60.0);
}

double VehicleSimulator::getAcceleration() const {
    return acceleration;
}

double VehicleSimulator::getSpeed() const{
    return speed;
}

double VehicleSimulator::getRPM() const{
    return rpm;
}

double VehicleSimulator::getThrottle() const{
    return  throttle;
}

double VehicleSimulator::getBrake() const{
    return brake;
}

int VehicleSimulator::getGear() const{
    return gear;
}

double VehicleSimulator::getEngineTemperature() const{
    return engineTemperature;
}

double VehicleSimulator::getElectricMotorTemperature() const{
    return MotorTemperature;
}

double VehicleSimulator::getOilPressure() const{
    return oilPressure;
}

double VehicleSimulator::getFuelLevel() const{
    return fuelLevel;
}

double VehicleSimulator::getGasConsumption() const {
    return fuelConsumption;
}


double VehicleSimulator::getFuelConsumption() const{
    return fuelConsumption;
}

double VehicleSimulator::getInstantConsumption() const{
    return instantConsumption;
}

double VehicleSimulator::getInverterTemperature() const{
    return inverterTemperature;
}

double VehicleSimulator::getBatteryVoltageLV() const{
    return batteryVoltageLV;
}

double VehicleSimulator::getBatteryVoltageHV() const{
    return batteryVoltageHV;
}

double VehicleSimulator::getBatterySOC() const{
    return batterySOC;
}

double VehicleSimulator::getBatteryTemperature() const{
    return batteryTemperatureHV;
}

double VehicleSimulator::getDistance() const{
    return kmDriven;
}

double VehicleSimulator::getEfficiency() const{
    return efficiency;
}