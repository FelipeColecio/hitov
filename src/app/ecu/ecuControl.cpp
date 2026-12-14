#include "/home/felipec/carpeta/hitov/src/app/ecu/ecuControl.hpp"
#include "/home/felipec/carpeta/hitov/tools/scaling/scaling.hpp"
#include <thread>

ECUControl::ECUControl(ECUGateway& gateway): gateway(gateway){sensores = gateway.getSensors();}
//O(n)
void ECUControl::validate(){
    setSensors(gateway.getSensors());
    if (ECUControl::criticalCondition(sensores) || ECUControl::warningCount(sensores) > 7){ // if condicion -> 2*O(n)
        state = ECUState::SAFE_STATE;
    }else if(ECUControl::warningCondition(sensores) || ECUControl::inconsistentMotion(sensores) || ECUControl::inconsistentThrottle(sensores)){// else condition -> 3*O(n)
        state = ECUState::DEGRADED;
    }else
        state = ECUState::OPERATIONAL;
}
void ECUControl::validate(std::vector<Sensor*> sens){
    if (ECUControl::criticalCondition(sens) || ECUControl::warningCount(sens) > 7){ // if condicion -> 2*O(n)
        state = ECUState::SAFE_STATE;
    }else if(ECUControl::warningCondition(sens) || ECUControl::inconsistentMotion(sens) || ECUControl::inconsistentThrottle(sens)){// else condition -> 3*O(n)
        state = ECUState::DEGRADED;
    }else
        state = ECUState::OPERATIONAL;
}
//O(1)
[[nodiscard]] ECUState ECUControl::getState() const{ return state; }
//O(1)
[[nodiscard]] const std::string ECUControl::getStateLabel(ECUState s) const { return ecuStateLabels.at(s);}
//O(1)
void ECUControl::setSensors(std::vector<Sensor*> s){ sensores = s; }

std::vector<Sensor*> ECUControl::getSensors(){ return sensores; }

//O(n)
void ECUControl::selfTest(){
    gateway.validate();//O(n)
    validate();//O(n)
}  
//O(1)
void ECUControl::powerOn(){ state = ECUState::INIT; }
//O(1)
void ECUControl::shutdown(){ state = ECUState::SHUTDOWN; } //realese resources

void ECUControl::safeState(){ state = ECUState::SAFE_STATE; } // Mostrar apagar vehiculo
//O(n)
void ECUControl::update() {
    gateway.updateSensors();//O(n)
    gateway.validate();//O(n)
    validate(); //O(n) 
    //evaluateState();//O(n)
};
//O(n)
void ECUControl::evaluateState(){
    /*if (!&gateway){
        if(state != ECUState::OFF && state != ECUState::SHUTDOWN) {
            safeState();
        }
        return ; 
    }*/
    switch (state){
        case ECUState::OFF:
            /* code */
            //Send command to dashboard to display mini start menu
            break;
        case ECUState::INIT:
            //Start resources
            selfTestStart = std::chrono::steady_clock::now();
            state = ECUState::SELF_TEST;
            gateway.updateSensors();
            break;
        case ECUState::SELF_TEST: {
            auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - selfTestStart).count();
            if(elapsed > 5000){
                selfTest();//O(n)
            }
            break;
        }
        case ECUState::OPERATIONAL:
            validate(sensores); //O(n)
            break;
        case ECUState::DEGRADED:
            validate(sensores);//O(n)
            //control actions
            break;
        case ECUState::SAFE_STATE:
            /* code */
            //control actions
            safeState();
            break;
        case ECUState::SHUTDOWN:
            //realease resources
            state = ECUState::OFF;
            break;
        default:
            break;
    }
}

//O(n)
bool ECUControl::warningCondition(std::vector<Sensor*>& s){
    return std::any_of(s.begin(), s.end(), [](Sensor* sens){ //O(n)
        float val = Scaling::raw2real_value(sens->getValue(),sens->getOffset(), sens->getFactor(), sens->getMin(), sens->getMax());
        return (val > sens->getDegMax() || val < sens->getDegMin());
    });
}
//O(n)
bool ECUControl::criticalCondition(std::vector<Sensor*>& s){
    return std::any_of(s.begin(), s.end(), [](Sensor* sens){ return // O(n)
        (sens->getName() == "Engine Temp" || sens->getName() == "Motor Temp" || 
        sens->getName() == "Inverter Temp" || sens->getName() == "Battery HV Temp" ||
        sens->getName() == "Oil Pressure" || sens->getName() == "Battery SOC" ||
        sens->getName() == "Fuel Level") &&
        (Scaling::raw2real_value(sens->getValue(), sens->getOffset(), sens->getFactor(),sens->getMin(), sens->getMax()) > sens->getDegMax() || 
        Scaling::raw2real_value(sens->getValue(), sens->getOffset(), sens->getFactor(),sens->getMin(), sens->getMax()) < sens->getDegMin());
    });
    //return  searchSensor(s, "Engine Temp")->getValue() > 110.0;
}
//O(n)
int ECUControl::warningCount(std::vector<Sensor*>& s){
    return std::count_if(s.begin(), s.end(), [](Sensor* sens){//O(n)
        return (sens->getStatus() != Status::VALID);
    });
}
//O(n)
bool ECUControl::inconsistentMotion(std::vector<Sensor*>& s){
    Sensor* RPMSens = searchSensor(s, "RPM");//O(n)
    Sensor* SpeedSens = searchSensor(s,"Speed");//O(n)
    float rpmval = Scaling::raw2real_value(RPMSens->getValue(), RPMSens->getOffset(), RPMSens->getFactor(), RPMSens->getMin(), RPMSens->getMax());
    float speedval = Scaling::raw2real_value(SpeedSens->getValue(), SpeedSens->getOffset(), SpeedSens->getFactor(), SpeedSens->getMin(), SpeedSens->getMax());
    return ((rpmval > RPMSens->getMax() && speedval == 0) || (rpmval < RPMSens->getMin()+50.0 && speedval > 0) );
}
//O(n)
bool ECUControl::inconsistentThrottle(std::vector<Sensor*>& s){
    Sensor* RPMSens = searchSensor(s, "RPM");//O(n)
    Sensor* TrotSens = searchSensor(s,"Speed");//O(n)
    float rpmval = Scaling::raw2real_value(RPMSens->getValue(), RPMSens->getOffset(), RPMSens->getFactor(), RPMSens->getMin(), RPMSens->getMax());
    float Trotval = Scaling::raw2real_value(TrotSens->getValue(), TrotSens->getOffset(), TrotSens->getFactor(), TrotSens->getMin(), TrotSens->getMax());
    return ((rpmval > RPMSens->getMax() && Trotval < 70) || (rpmval < RPMSens->getMin()+50.0 && Trotval > 10) );
}

//Complejidad de la función O(n)
Sensor* ECUControl::searchSensor(const std::vector<Sensor*>& s, const std::string& name){// Paso de vector por referencia -> O(1)
    auto it = (std::find_if(s.begin(), s.end(), [&name](const Sensor* sen){return sen != nullptr && sen->getName() == name;})); //funcion lambda -> O(n)
    return (it != s.end()) ? *it : nullptr;
}