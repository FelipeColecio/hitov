#pragma once
#include "/home/felipec/carpeta/hitov/src/app/ecu/ecuGateway.hpp"
#include <map>
#include <string>
#include <iostream>

enum class ECUState: uint8_t {OFF = 0, INIT = 1, SELF_TEST = 2, OPERATIONAL = 3, DEGRADED = 4, SAFE_STATE = 5, SHUTDOWN = 6};
std::map<const ECUState, std::string> static const ecuStateLabels{{ECUState::OFF, "OFF"},{ECUState::INIT, "init"}, 
        {ECUState::SELF_TEST, "self-test"}, {ECUState::OPERATIONAL, "operational"}, {ECUState::DEGRADED, "degraded"}, 
        {ECUState::SAFE_STATE, "safe state"}, {ECUState::SHUTDOWN, "shutdown"}};
class ECUControl{
private:
    ECUState state{ECUState::OFF};
    ECUGateway& gateway;
    std::vector<Sensor*> sensores;
    std::chrono::steady_clock::time_point selfTestStart{};
public:
    ECUControl(ECUGateway& gateway);
    void validate();
    void validate(std::vector<Sensor*> sens);
    [[nodiscard]] ECUState getState() const;
    [[nodiscard]] const std::string getStateLabel(ECUState s) const ;
    void setSensors(std::vector<Sensor*>);
    std::vector<Sensor*> getSensors();
    void selfTest();
    void powerOn();
    void shutdown();
    void update();
    void evaluateState();
    void safeState();
    bool warningCondition(std::vector<Sensor*>& sens);
    bool criticalCondition(std::vector<Sensor*>& sens);
    int warningCount(std::vector<Sensor*>& s);
    bool inconsistentMotion(std::vector<Sensor*>& s);
    bool inconsistentThrottle(std::vector<Sensor*>& s);
    //constexpr bool motorForced(); // only constexpr when is a hpp file only when is hpp and cpp dont use it
    Sensor* searchSensor(const std::vector<Sensor*>& s,const std::string& nombre);  // O(n)
};

