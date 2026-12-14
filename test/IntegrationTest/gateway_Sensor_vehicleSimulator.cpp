#include <iostream>
#include <iomanip>
#include <thread>

#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/vehicleSimulator.hpp"
#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/sensor.hpp"
#include "/home/felipec/carpeta/hitov/src/app/ecu/ecuGateway.hpp"


std::string_view status2string(const Status sts);
int main(){
    VehicleSimulator car(12345);
    ECUGateway gateway(car);
    auto start = std::chrono::steady_clock::now();
    auto actualTime = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(actualTime - start);
    while(gateway.getcycle() < 180){
        system("clear");
        //std::cout << "\033[2J\033[1;1H";
        gateway.updateSensors(car.getSensors());
        gateway.validate();
        float val;
        std::cout << "=================  Sensores  ====================\n";
        std::cout << std::fixed << std::setprecision(2); 
        std::cout << std::setw(22)<< "Sensor" << std::setw(10) << "Value" << std::setw(9) << "Units" << std::setw(9) << "Status\n";
        for (Sensor* s : gateway.getSensors()){
            val = Scaling::raw2real_value(s->getValue(), s->getOffset(), s->getFactor(), s->getPhiMin(), s->getPhiMax());
            std::cout << std::setw(22) << s->getName() << std::setw(10) << val << std::setw(9) << s->getUnits() << std::setw(9) << status2string(s->getStatus()) << "\n";
        }
        std::cout << "Cycle: " << gateway.getcycle() << "\n";
        std::cout << "==================================================\n"; 
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        actualTime = std::chrono::steady_clock::now();
        elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(actualTime - start);
        car.update(elapsed);
    };
    return 0;
}

std::string_view status2string(const Status sts){
    switch (sts){
    case Status::INVALID:
        return "INVALID";
    case Status::VALID:
        return "VALID";
    case Status::MISSING:
        return "MISSING";
    default:
        return "UNKNOWN";
    }
}
