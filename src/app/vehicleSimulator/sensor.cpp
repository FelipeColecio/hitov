#include "/home/felipec/carpeta/hitov/src/app/vehicleSimulator/sensor.hpp"

Sensor::Sensor(uint16_t id, std::string_view name, std::string_view units, uint16_t adc):
    id(id), name(name), units(units), adcMax(adc)
    {};
    
[[nodiscard]] uint16_t Sensor::getId() const{return id;}
[[nodiscard]] std::string_view Sensor::getName() const{return name;}
[[nodiscard]] std::string_view Sensor::getUnits() const{return units;}
[[nodiscard]] Status Sensor::getStatus() const{return status;}

[[nodiscard]] uint16_t Sensor::getValue() const{return value;}
[[nodiscard]] float Sensor::getPhiMin() const{return phisicalMin;}
[[nodiscard]] float Sensor::getPhiMax() const{return phisicalMax;}
[[nodiscard]] float Sensor::getDegMin() const{return degradedMin;}
[[nodiscard]] float Sensor::getDegMax() const{return degradedMax;}
[[nodiscard]] float Sensor::getMin() const{return min;}
[[nodiscard]] float Sensor::getMax() const{return max;}

[[nodiscard]] float Sensor::getFactor() const{return factor;}
[[nodiscard]] float Sensor::getOffset() const{return offset;}
[[nodiscard]] uint16_t Sensor::getADC() const {return adcMax;}

[[nodiscard]] uint8_t Sensor::getAge() const{return age;}
void Sensor::setValue(float newValue){
    value = Scaling::real2raw_value(newValue, adcMax, factor, offset);
}
void Sensor::setStatus(const Status s){
    status = s;
}
void Sensor::SetAge(uint8_t a){age = a;}

void Sensor::init(const float val, const float PMax, const float DMax, const float Max, const float  PMin, const float  DMin, const float  Min){
    phisicalMax = PMax;
    phisicalMin = PMin-0.1;
    degradedMax = DMax;
    degradedMin = DMin;
    max = Max;
    min = Min;
    factor = (phisicalMax-phisicalMin)/adcMax;
    offset = phisicalMin; 
    value = Scaling::real2raw_value(val, adcMax, factor, offset);
}
std::string Sensor::getValidationLabels(Status s) const { return validLabels.at(s); }