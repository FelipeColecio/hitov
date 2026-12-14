#include <atomic>
#include <chrono>
#include <mutex>
#include <thread>
#include "vehicleSimulator.hpp"
#include "ecuGateway.hpp"
#include "ecuControl.hpp"
#include "dashboard.hpp"
#include "dataLogger.hpp"

int main() {
    std::atomic<bool> turnOn{true};
    std::mutex dataMutex;
    VehicleSimulator car(12345);
    ECUGateway gateway(car);
    ECUControl control(gateway);
    Dashboard dashboard(control, gateway, dataMutex, turnOn);

    std::thread simThread([&] { 
        auto start = std::chrono::steady_clock::time_point{};
        auto now = std::chrono::steady_clock::time_point{};
        auto elapsed = std::chrono::milliseconds::zero();
        auto selfTestStart = std::chrono::steady_clock::time_point{};
        auto testElapsed = std::chrono::seconds{};
        ECUState prevState = ECUState::OFF;
        ECUState state = control.getState();
        Logger filecsv("ecu.csv");
        Logger fileb("ecu.fc");
        while(turnOn){
            now = std::chrono::steady_clock::now();
            {
                std::lock_guard<std::mutex> lock(dataMutex);
                control.evaluateState();
                state = control.getState();
                if (prevState != ECUState::OPERATIONAL && state == ECUState::OPERATIONAL) {
                    start = now;
                }
                prevState = state;

                if (state == ECUState::SELF_TEST) {
                    if (selfTestStart == std::chrono::steady_clock::time_point{}) {
                        selfTestStart = now;
                    }
                    testElapsed = std::chrono::duration_cast<std::chrono::seconds>(now - selfTestStart);
                    if (testElapsed.count() >= 5) {
                        // Aquí llamas a lo que haga que tu ECU pase de SELF_TEST a OPERATIONAL
                        // (ej. control.finishSelfTest() o control.evaluateState())
                        selfTestStart = {}; // Resetea para el próximo encendido
                    }
                }else{
                    selfTestStart = {};
                }

                if (state == ECUState::OPERATIONAL || state == ECUState::DEGRADED || state == ECUState::SAFE_STATE) {
                    elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - start);
                    car.update(elapsed);
                    /* //encapsulamiento en control.update
                    gateway.updateSensors(car.getSensors()); // gateway.updateSensores();
                    gateway.validate();
                    control.validate();
                    */
                    control.update();
                    filecsv.fileWriter(gateway, control);
                    fileb.fileWriter(gateway, control);
                }
            }
            dashboard.postUpdate();
            std::this_thread::sleep_until(now + std::chrono::milliseconds(100));
        }
    });
    dashboard.renderLoop();
    turnOn = false;
    if (simThread.joinable()) {
        simThread.join();
    }

    return 0;
}
/*
int main(){
    bool turnOn = 1;
    VehicleSimulator car(12345);
    ECUGateway gateway(car);
    ECUControl control(gateway);
    Dashboard dashboard(control, gateway);

    std::thread loop([&turnOn, &control, &gateway, &dashboard, &car]{
        auto start = std::chrono::steady_clock::now();
        while(turnOn){
            auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - start);
            car.update(elapsed);
            gateway.validate();
            control.update();
            control.evaluateState();
            dashboard.postUpdate();
            std::this_thread::sleep_until(now + std::chrono::milliseconds(200));
        }
    });
    dashboard.renderLoop();
    if(loop.joinable()){loop.join();}
    return 0;
};
*/
