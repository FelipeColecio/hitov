#pragma once
#include <vector>
#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/vehicleSimulator.hpp"
#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/sensor.hpp"
#include "/home/felipec/carpeta/hitov/tools/scaling/scaling.hpp"

class ECUGateway{
private:
    VehicleSimulator& car;
    
    Sensor speed;//{0x00,"Speed", "km/h"};
    Sensor rpm;//{0x01, "RPM", "RPM"};
    Sensor throttle;//{0X02, "Throttle", "%"};
    Sensor brake;//{0x03, "Brake", "%"};
    Sensor gear;//{0x04, "Gear", "Gear"};
    Sensor engineTemperature;//{0x05, "Engine Temp", "C"};
    Sensor electricMotorTemperature;//{0x06, "Electric Motor Temp", "C"};
    Sensor oilPressure;//{0x07, "Oil Pressure", "BAR"};
    Sensor fuelLevel;//{0x08, "Fuel Level", "L"};
    Sensor fuelConsumption;//{0x09, "Fuel Consumption", "L"};
    Sensor instantConsumption;//{0x0A, "Instant Consumption", "L/100km"};//{10, "Instant Consumption", "L/100km"}
    Sensor inverterTemperature;//{0x0B, "Inverter Temp", "C"};//{11, "Inverter Temp", "C"}
    Sensor batteryVoltageLV;//{0x0C, "Battery Voltage LV", "V"};//{12, Battery voltage LV", "V"}
    Sensor batteryVoltageHV;//{0x0D, "Battery Voltage HV", "V"};//{13, "Battery voltage HV", "V"}
    Sensor batterySOC;//{0x0E, "Battery SOC", "%"};//{14, "Battery SOC", "%"}
    Sensor batteryTemperatureHV;//{0x0F, "Battery Temp HV", "C"};//{15,"Battery Temp HV", "C"}

    std::vector<Sensor*> sensors{};

    uint32_t cycle{0};

public:
    ECUGateway(VehicleSimulator& sim);

    //Singleton patron to run only one instance
    ECUGateway(const ECUGateway&) = delete;
    ECUGateway& operator=(const ECUGateway&) = delete;

    //functions
    //[[nodiscard]] constexpr std::vector<Sensor*> init(VehicleSimulator& s); //to implement it need private setters
    [[nodiscard]] std::vector<Sensor*> getSensors();
    [[nodiscard]] VehicleSimulator* getSimulator() const;
    void validate();
    //GateWayReport runDiagnostics();
    //void showReport() const;
    void updateSensors(std::vector<float> sens);
    void updateSensors();
    uint32_t getcycle();
};
