#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/sensor.hpp"
#include <cassert>
#include <iostream>

Status validate(Sensor sens);
bool degraded(Sensor sens);
bool operational(Sensor sens);
bool critical(Sensor sens);
int main(){

    Sensor speed(0x00,"Speed", "km/h");
    speed.init(0.0, 270.0, 230.0, 210.0, -10, -5, 0);
    //Phisical limit validation in gateway
    speed.setValue(-10.1); assert(validate(speed) == Status::INVALID);
    speed.setValue(-9.9); assert(validate(speed) == Status::VALID);
    speed.setValue(269.9); assert(validate(speed) == Status::VALID);
    speed.setValue(270.1); assert(validate(speed) == Status::INVALID);
    //Signal Lost 
    speed.setValue(90);
    speed.SetAge(3); assert(validate(speed) == Status::VALID);
    speed.SetAge(4); assert(validate(speed) == Status::VALID);
    speed.SetAge(5); assert(validate(speed) == Status::MISSING);
    //Ranges validatioin in Control
    speed.SetAge(3);
    //critical low limit
    speed.setValue(-5.1); assert(critical(speed));
    //degraded low limit
    speed.setValue(-5); assert(degraded(speed));
    speed.setValue(-4.9); assert(degraded(speed));
    speed.setValue(-0.1); assert(degraded(speed));
    //operational low limit
    speed.setValue(0); assert(operational(speed));
    speed.setValue(0.1); assert(operational(speed));
    //opertaional upper limit
    speed.setValue(109.9); assert(operational(speed));
    speed.setValue(110); assert(operational(speed));
    //degraded upper limit
    speed.setValue(110.1); assert(degraded(speed));
    speed.setValue(229.9); assert(degraded(speed));
    speed.setValue(230.0); assert(degraded(speed));
    //critical upper limit
    speed.setValue(230.1); assert(critical(speed));

    std::cout << "Sensor Limits -> TEST PASSED\n";
}
Status validate(Sensor sens){
    if(sens.getAge() < 5){
        float val = Scaling::raw2real_value(sens.getValue(),sens.getOffset(), sens.getFactor(),sens.getPhiMin(),sens.getPhiMax());
        if(val >= sens.getPhiMax() || val <= sens.getPhiMin()){
            sens.setStatus(Status::INVALID);
        }else{
            sens.setStatus(Status::VALID);
        }
    }else
        sens.setStatus(Status::MISSING);
    return sens.getStatus();
}

bool degraded(Sensor sens){
    float val = Scaling::raw2real_value(sens.getValue(),sens.getOffset(), sens.getFactor(),sens.getPhiMin(),sens.getPhiMax());
    return (val <= sens.getDegMax() || val >= sens.getDegMin());
}

bool operational(Sensor sens){
    float val = Scaling::raw2real_value(sens.getValue(),sens.getOffset(), sens.getFactor(),sens.getPhiMin(),sens.getPhiMax());
    return (val <= sens.getMax() || val >= sens.getMin());
}
bool critical(Sensor sens){
    float val = Scaling::raw2real_value(sens.getValue(),sens.getOffset(), sens.getFactor(),sens.getPhiMin(),sens.getPhiMax());
    return (val > sens.getDegMax() || val < sens.getDegMin());
}