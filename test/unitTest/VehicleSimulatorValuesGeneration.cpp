#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/vehicleSimulator.hpp"
#include <thread>
#include <iomanip>
#include <iostream>

void showDashboard(VehicleSimulator car){
    system("clear");
    //std::cout << "\033[2J\033[1;1H";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "================================================================================\n";
    std::cout << std::setw(25) << "Speed: " << std::setw(8) << car.getSpeed() << " km/h\n";
    std::cout << std::setw(25) << "RPM:  " << std::setw(8) << static_cast<int> (car.getRPM()) << " RPM\n";
    std::cout << std::setw(25) << "Transmission: " << std::setw(8) << car.getGear() << " \n";
    std::cout << std::setw(25) << "Distance: " << std::setw(8) << car.getDistance() << " km\n";
    std::cout << std::setw(25) << "Performance: " << std::setw(8) << car.getEfficiency() << " L/100km\n";
    std::cout << std::setw(25) << "Instant performance: " << std::setw(8) << car.getInstantConsumption() << " L/100km\n";
    std::cout << std::setw(25) << "Engine Temperature: " << std::setw(8) << car.getEngineTemperature() << " °C\n";
    std::cout << std::setw(25) << "Motor Temperature: " << std::setw(8) << car.getElectricMotorTemperature() << " °C\n";
    std::cout << std::setw(25) << "Oil Pressure: " << std::setw(8) << car.getOilPressure() << " BAR\n";
    std::cout << std::setw(25) << "Inverter Temperature: " << std::setw(8) << car.getInverterTemperature() << " °C\n";
    std::cout << std::setw(25) << "Battery voltage (12V): " << std::setw(8) << car.getBatteryVoltageLV() << " V\n";
    std::cout << std::setw(25) << "Battery voltage (48V): " << std::setw(8) << car.getBatteryVoltageHV() << " V\n";
    std::cout << std::setw(25) << "Battery SoC: " << std::setw(8) << car.getBatterySOC() << " %\n";
    std::cout << std::setw(25) << "Battery Temperature: " << std::setw(8) << car.getBatteryTemperature() << " °C\n\n";
    std::cout << "================================================================================\n\n";
    std::cout << std::setw(25) << "Brake: " << std::setw(8) << car.getBrake() << " %\n";
    std::cout << std::setw(25) << "Throttle:  " << std::setw(8) << car.getThrottle() << " %\n";
    std::cout << std::setw(25) << "Fuel Gauge:  " << std::setw(8) << car.getFuelLevel() << " %\n";
}

int main() {
    VehicleSimulator car(12345);
    auto start = std::chrono::steady_clock::now();
    auto end = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::milliseconds::zero();
    while (elapsed.count() < 60000) {
        end = std::chrono::steady_clock::now();
        elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        car.update(elapsed);
        showDashboard(car);
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
    return 0;
}