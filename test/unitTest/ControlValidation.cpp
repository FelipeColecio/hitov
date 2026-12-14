#include <iostream>
#include <iomanip>
#include <thread>
#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/vehicleSimulator.hpp"
#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/sensor.hpp"
#include "/home/felipec/carpeta/hitov/src/app/ecu/ecuGateway.hpp"
#include "/home/felipec/carpeta/hitov/src/app/ecu/ecuControl.hpp"

#include <cassert>
/*
    speed  -10 to 270  negative value induced by noise in sensor  (Maybe its better star from 0)
    rpm -10 to 8000  negative value induced by noise in sensor   (Sensor reach 0? I remeber a 0.5V offset needs deep search and revision)
    throttle -10 to 110  negative value induced by noise in sensor (needs upgrade to read two sensors for security)
    brake -10 to 110 negative value induced by noise in sensor 
    gear 1 - 6 (Needs implementation to use only int and delete limits it doest need it)
    engineTemperature -40 to 130 
    electricMotorTemperature -40 to 130
    oilPressure 0 to 10
    fuelLevel 0 to 46
    fuelConsumption 0 to 46
    instantConsumption 0 to 35
    inverterTemperature -40 to 130
    batteryVoltageLV  9.5 to 16
    batteryVoltageHV  40 to 56
    batterySOC 0 to 105
    batteryTemperatureHV -20 to 70
*/
bool validation(ECUControl& control, std::vector<Sensor*>);
bool ageValidation(ECUGateway& gw);
int main(){
    VehicleSimulator car(12345);
    ECUGateway gateway(car);
    ECUControl control(gateway);
    std::vector<float> datosSensores = car.getSensors();
    //All sensor valid
    std::cout << "Test Control sensors limits validation   ->   ";
    gateway.updateSensors(datosSensores);
    control.setSensors(gateway.getSensors());
    validation(control, control.getSensors());
    
    //Speed out of range
    datosSensores.at(0) = 270.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(0) = -10.1f; // speed below min range
    gateway.updateSensors(datosSensores);  assert(validation(control, gateway.getSensors()));
    //rpm out of range 
    datosSensores.at(0) = 50.0f;
    datosSensores.at(1) = 8000.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(1) = -10.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //trothle out of range
    datosSensores.at(1) = 800.0f;
    datosSensores.at(2) = 110.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(2) = -10.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //brake out of range
    datosSensores.at(2) = 15.0f;
    datosSensores.at(3) = 110.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(3) = -10.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //gear out of range  // does not apply it's not a conventional sensor with limits
    //engine temperature out of range
    datosSensores.at(3) = 15.0f;
    datosSensores.at(4) = 1;
    datosSensores.at(5) = 130.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(5) = -40.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //motor temperature out of range
    datosSensores.at(5) = 70.0f;
    datosSensores.at(6) = 130.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(6) = -40.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //oil preassure out of range
    datosSensores.at(6) = 70.0f;
    datosSensores.at(7) = 10.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(7) = -0.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //fuel level out of range
    datosSensores.at(7) = 5.0f;
    datosSensores.at(8) = 46.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(8) = -0.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //fuel consumption out of range
    //datosSensores.at(8) = 30.0f;
    //datosSensores.at(9) = 46.1f; // speed over max range
    /*gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(9) = -0.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //instant cosumption out of range
    datosSensores.at(9) = 8.0f;
    datosSensores.at(10) = 30.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(10) = -0.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //inverter temperature out of range
    datosSensores.at(10) = 12.0f;
    datosSensores.at(11) = 130.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(11) = -40.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //LV battery voltage out of range
    datosSensores.at(11) = 70.0f;
    datosSensores.at(12) = 16.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(12) = 9.4f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //HV battery voltage out of range
    datosSensores.at(12) = 12.0f;
    datosSensores.at(13) = 56.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(13) = 39.9f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //HV battery SOC out of range
    datosSensores.at(13) = 50.0f;
    datosSensores.at(14) = 100.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(14) = -0.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    //HV battery temperrature out of range
    datosSensores.at(14) = 80.0f;
    datosSensores.at(15) = 70.1f; // speed over max range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    datosSensores.at(15) = -20.1f; // speed below min range
    gateway.updateSensors(datosSensores);    assert(validation(control, gateway.getSensors()));
    */
    std::cout << "TEST PASSED!\n";

    std::cout << "Test Gateway sensors age validation      ->   ";
    std::vector<Sensor*> ss = gateway.getSensors();
    //Sensors age correct
    assert(!ageValidation(gateway));
    //Speed age validation
    ss.at(0)->SetAge(5); assert(ageValidation(gateway));
    //RPM age validation
    ss.at(0)->SetAge(0); 
    ss.at(1)->SetAge(5); assert(ageValidation(gateway));
    //throttle age validation
    ss.at(1)->SetAge(0); 
    ss.at(2)->SetAge(5); assert(ageValidation(gateway));
    //brake age validation
    ss.at(2)->SetAge(0); 
    ss.at(3)->SetAge(5); assert(ageValidation(gateway));
    //gear age validation
    ss.at(3)->SetAge(0); 
    ss.at(4)->SetAge(5); assert(ageValidation(gateway));
    //engineTemperature age validation
    ss.at(4)->SetAge(0); 
    ss.at(5)->SetAge(5); assert(ageValidation(gateway));
    //electricMotorTemperature age validation
    ss.at(5)->SetAge(0); 
    ss.at(6)->SetAge(5); assert(ageValidation(gateway));
    //oilPressure age validation
    ss.at(6)->SetAge(0); 
    ss.at(7)->SetAge(5); assert(ageValidation(gateway));
    //fuelLevel age validation
    ss.at(7)->SetAge(0); 
    ss.at(8)->SetAge(5); assert(ageValidation(gateway));
    //fuelConsumption age validation
    ss.at(8)->SetAge(0); 
    ss.at(9)->SetAge(5); assert(ageValidation(gateway));
    //instantConsumption age validation
    ss.at(9)->SetAge(0); 
    ss.at(10)->SetAge(5); assert(ageValidation(gateway));
    //inverterTemperature age validation
    ss.at(10)->SetAge(0); 
    ss.at(11)->SetAge(5); assert(ageValidation(gateway));
    //batteryVoltageLV  age validation
    ss.at(11)->SetAge(0); 
    ss.at(12)->SetAge(5); assert(ageValidation(gateway));
    //batteryVoltageHV age validation
    ss.at(12)->SetAge(0); 
    ss.at(13)->SetAge(5); assert(ageValidation(gateway));
    //batterySOC age validation
    ss.at(13)->SetAge(0); 
    ss.at(14)->SetAge(5); assert(ageValidation(gateway));
    //batteryTemperatureHV age validation
    ss.at(14)->SetAge(0); 
    ss.at(15)->SetAge(5); assert(ageValidation(gateway));

    std::cout << "TEST PASSED!\n";
    

    return 0;
}

bool validation(ECUControl& ctrl, std::vector<Sensor*> sens){
    ctrl.validate(sens);
    bool bb = false;
    for (Sensor* s: ctrl.getSensors()){    
        float val = Scaling::raw2real_value(s->getValue(),s->getOffset(), s->getFactor(), s->getMin(), s->getMax());
        if (val > s->getDegMax() || val < s->getDegMin()){
            //std::cout << s->getName() << " val: " << s->getValue() << "real: " << val << " degmax: " << s->getDegMax() << " degmin: " << s->getMin() << " \n";
            bb = true;
        }
    }
    return bb;
}
bool ageValidation(ECUGateway& gw){
    gw.validate();
    for (Sensor* s: gw.getSensors()){    
        if (s->getStatus() == Status::MISSING){
            return true;
        }
    }
    return false;
}
