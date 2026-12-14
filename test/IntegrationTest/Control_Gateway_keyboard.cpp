#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>

#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/vehicleSimulator.hpp"
#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/sensor.hpp"
#include "/home/felipec/carpeta/hitov/src/app/ecu/ecuGateway.hpp"
#include "/home/felipec/carpeta/hitov/src/app/ecu/ecuControl.hpp"
#include "/home/felipec/carpeta/hitov/tools/keyboard/KB_Detection.hpp"

void quitFunction(){
    for (int i = 5; i > 0; i--){
        std::cout << "\rExit simulation in ... " << i << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    system("clear");
    std::cout << "Simulación terminada\n" << std::flush;
}
void offFunction(){
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    system("clear");
    std::cout << "\rTurn off vehicle ... " << std::flush;
    std::this_thread::sleep_for(std::chrono::seconds(2));
}
void RenderStartMenu(ECUState state, KeyAction key){
    system("clear");
    if(key == KeyAction::QUIT){
        system("clear");
        quitFunction();
    }
    if( key == KeyAction::START ){
        system("clear");
        std::cout << "\rVehicle on" << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
    if( key == KeyAction::NONE){
        auto now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        double wave = (std::sin(now / 400.0) + 1.0) / 2.0; 
        int brightness = static_cast<int>(150 + wave * 105); 
        system("clear");
        std::cout << "\033[?25l" << std::flush;
        std::cout << "========= SISTEMA ECU APAGADO =========\n\n" << std::flush;
        std::cout << "\033[38;2;" << brightness << ";" << brightness << ";" << brightness << "m"
                << " [S / ENTER] Encender   [Q / ESC] Salir"
                << "\033[0m\n" << std::flush;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
}

void renderMainMenu(ECUGateway& gateway, ECUControl& control){
    float val;
    system("clear");
    std::cout << "=================  Sensores  ====================\n";
    std::cout << std::fixed << std::setprecision(2); 
    std::cout << std::setw(22)<< "Sensor" << std::setw(10) << "Value" << std::setw(9) << "Units" << std::setw(9) << "Status\n";
    for (Sensor* s : gateway.getSensors()){
        val = Scaling::raw2real_value(s->getValue(), s->getOffset(), s->getFactor(), s->getPhiMin(), s->getPhiMax());
        std::cout << std::setw(22) << s->getName() << std::setw(10) << val << std::setw(9) << s->getUnits() << std::setw(9) << s->getValidationLabels(s->getStatus()) << "\n";
    }
    std::cout << "Cycle: " << gateway.getcycle() << "\n";
    std::cout << "==================================================\n"; 
    std::cout << "===================  Control  ====================\n"; 
    std::cout << "State: " << control.getStateLabel(control.getState()) << "\n";
}

int main(){
    VehicleSimulator car(12345);
    ECUGateway gateway(car);
    ECUControl control(gateway);
    KeyBoardDetector kbd;
    KeyAction action = KeyAction::NONE;
    auto start = std::chrono::steady_clock::now();
    auto actualTime = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(actualTime - start);
    ECUState state = control.getState();
    while(gateway.getcycle() < 30){
        actualTime = std::chrono::steady_clock::now();
        elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(actualTime - start);
        control.evaluateState();
        state = control.getState();
        action = kbd.keyPoll();
        gateway.updateSensors();
        if(state == ECUState::OFF){
            RenderStartMenu(state, action);
            if(action == KeyAction::QUIT){break;}
            if(action == KeyAction::START){control.powerOn();}
            start = std::chrono::steady_clock::now();
        }
        if(state == ECUState::SELF_TEST){
            system("clear");
            std::cout << "Self-Test " << std::flush;
            for (int i = 0; i < 5; i++){
                std::cout << ". " << std::flush;
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
            std::cout << "end\n" << std::flush;
        }
        if(state == ECUState::OPERATIONAL || state == ECUState::DEGRADED || state == ECUState::SAFE_STATE){
            if(action == KeyAction::OFF){
                control.shutdown(); 
                offFunction(); 
                continue;
            }
            if(action == KeyAction::QUIT){system("clear"); quitFunction(); break;}        
            gateway.updateSensors(car.getSensors());
            gateway.validate();
            control.update();
            renderMainMenu(gateway, control);
            actualTime = std::chrono::steady_clock::now();
            elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(actualTime - start);
            car.update(elapsed);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    };
    return 0;
}
