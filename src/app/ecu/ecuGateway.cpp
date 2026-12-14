#include "/home/felipec/carpeta/hitov/src/app/ecu/ecuGateway.hpp"

#include <iostream>
#include <iomanip>
//id, name, units, value, factor, PMax, DMax, Max, PMin, DMin, Min, offset, timeout, cycles, Status 
ECUGateway::ECUGateway(VehicleSimulator& sim):
    car(sim),
    speed(0x00,"Speed", "km/h"), 
    rpm(0x01, "RPM", "RPM"), // min 0 for when the engine is off
    throttle(0X02, "Throttle", "%"), 
    brake(0x03, "Brake", "%"), gear(0x04, "Gear", "Gear"),
    engineTemperature(0x05, "Engine Temp", "C"), 
    electricMotorTemperature(0x06, "Motor Temp", "C"),
    oilPressure(0x07, "Oil Pressure", "BAR"),
    fuelLevel(0x08, "Fuel Level", "L"),
    fuelConsumption(0x09, "Fuel Consumption", "L"),
    instantConsumption(0x0A, "Instant Consumption", "L/100km"), // min 0 assuming idle
    inverterTemperature(0x0B, "Inverter Temp", "C"),
    batteryVoltageLV(0x0C, "Battery Voltage LV", "V"),
    batteryVoltageHV(0x0D, "Battery Voltage HV", "V"),
    batterySOC(0x0E, "Battery SOC", "%"),
    batteryTemperatureHV(0x0F, "Battery HV Temp", "C")
{
    // Store the sensors' memory addresses in the vector
    speed.init(0.0, 270.0, 230.0, 210.0, -10, -5, 0);//negatives due to 0 to 0.5 voltage shift in adc conversion
    rpm.init(0.0, 8000.0, 7000.0, 5000.0, 300, 500, 700);
    throttle.init(0.0, 110.0, 105.0, 100.0, -10.0, -5.0, 0.0);
    brake.init(0.0, 110.0, 105.0, 100.0, -10.0, -5.0, 0.0);
    gear.init(0.0, 6.0, 6.0, 6.0, 0.0, 0.0, 0.0);
    engineTemperature.init(25.0, 130.0, 120.0, 110.0, -40.0, -30.0, -20.0);
    electricMotorTemperature.init(25.0, 130.0, 120.0, 110.0, -40.0, -30.0, -20.0);
    oilPressure.init(3.0, 10.0, 7.0, 4.0, 0.0, 2.0, 2.5);
    fuelLevel.init(45.0, 46.0, 45.5, 45.0, 0.0, 5.0, 10.0);
    fuelConsumption.init(1.0, 46.0, 45.5, 45.0, 0.0, 0.0, 0.0);
    instantConsumption.init(0.0, 35.0, 30.0, 25.0, 0, 2, 5);
    inverterTemperature.init(25.0, 130.0, 120.0, 110.0, -40, -30, -20);
    batteryVoltageLV.init(12.0, 16.0, 15.0, 14.5, 9.5, 10, 10.5);
    batteryVoltageHV.init(50.0, 56.0, 55.0, 54.0, 40, 42, 43);
    batterySOC.init(80.0, 100.0, 99.5, 99.0, 0.0, 5.0, 10.0);
    batteryTemperatureHV.init(25.0, 70.0, 60.0, 50.0, -20, -10, 0);
    sensors = {
        &speed, &rpm, &throttle, &brake, &gear,
        &engineTemperature, &electricMotorTemperature, &oilPressure,
        &fuelLevel, &fuelConsumption, &instantConsumption,
        &inverterTemperature, &batteryVoltageLV, &batteryVoltageHV, &batterySOC, &batteryTemperatureHV
    };
}

VehicleSimulator* ECUGateway::getSimulator() const { return &car;}
std::vector<Sensor*> ECUGateway::getSensors() { return sensors;}
//[[nodiscard]] constexpr std::vector<Sensor*> init(VehicleSimulator& s){}

void ECUGateway::validate(){
    for (Sensor* s: sensors)
    {
        if(s->getAge() < 5){
            float val = Scaling::raw2real_value(s->getValue(), s->getOffset(), s->getFactor(), s->getPhiMin(), s->getPhiMax());
            if(val >= s->getPhiMax() || val <= s->getPhiMin()){
                s->setStatus(Status::INVALID);
                s->SetAge(s->getAge()+1);
            }else{
                s->setStatus(Status::VALID);
                s->SetAge(0);
            }
        }else
            s->setStatus(Status::MISSING);
    }
    
}

void ECUGateway::updateSensors(std::vector<float> sens){
    cycle++;
    if (!&car) return; // Guard against a null pointer
    
    for (size_t i = 0; i < sensors.size(); i++){
        sensors.at(i)->setValue(sens.at(i));
    }
}

void ECUGateway::updateSensors(){
    cycle++;
    //if (!&car) return; // Guard against a null pointer
    speed.setValue(car.getSpeed());
    rpm.setValue(car.getRPM());
    throttle.setValue(car.getThrottle());
    brake.setValue(car.getBrake());
    gear.setValue(car.getGear());
    engineTemperature.setValue(car.getEngineTemperature());
    electricMotorTemperature.setValue(car.getElectricMotorTemperature());
    oilPressure.setValue(car.getOilPressure());
    fuelLevel.setValue(car.getFuelLevel());
    fuelConsumption.setValue(car.getFuelConsumption());
    instantConsumption.setValue(car.getInstantConsumption());
    inverterTemperature.setValue(car.getInverterTemperature());
    batteryVoltageLV.setValue(car.getBatteryVoltageLV());
    batteryVoltageHV.setValue(car.getBatteryVoltageHV());
    batterySOC.setValue(car.getBatterySOC());
    batteryTemperatureHV.setValue(car.getBatteryTemperature());
}
uint32_t ECUGateway::getcycle(){
    return cycle;
}
