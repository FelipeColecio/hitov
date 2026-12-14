#pragma once
#include <string>
#include <cstdint>
#include <string_view>
#include "/home/felipec/carpeta/hitov/tools/scaling/scaling.hpp"
#include <map>

enum class Status: uint8_t{ VALID = 0, INVALID = 1, MISSING = 2};
// Save resource using uint8_t (1Byte) insted of enum class(4Bytes) 0=valid, 1=invalid, 2=missing //only for uC or uP

inline const std::map<Status, std::string> validLabels{{Status::VALID, "VALID"}, {Status::INVALID, "INVALID"}, {Status::MISSING, "MISSING"}};

class Sensor {
private:
    //Sensor credentials
    uint16_t id;
    std::string_view name;
    std::string_view units;
    Status status{Status::VALID};

    //Value and limits
    uint16_t value{0};
    float phisicalMax{0};
    float phisicalMin{0};
    float degradedMax{0};
    float degradedMin{0};
    float min{0};
    float max{0};

    //scaling
    float factor{1};
    float offset{0};
    uint16_t adcMax;

    //Temporal validity
    uint8_t age{0};

public:
    //static inline const std::map<Status, std::string> validLabels{{Status::VALID, "VALID"}, {Status::INVALID, "INVALID"}, {Status::MISSING, "MISSING"}};
    //Maps are const by definition then its no need to do : std::map<constStatus, const std::string>
    Sensor(uint16_t id, std::string_view name, std::string_view units, uint16_t adcM = 4095);
    
    [[nodiscard]] uint16_t getId() const;
    [[nodiscard]] std::string_view getName() const;
    [[nodiscard]] std::string_view getUnits() const;
    [[nodiscard]] Status getStatus() const;

    [[nodiscard]] uint16_t getValue() const;
    [[nodiscard]] float getPhiMin() const;
    [[nodiscard]] float getPhiMax() const;
    [[nodiscard]] float getDegMin() const;
    [[nodiscard]] float getDegMax() const;
    [[nodiscard]] float getMin() const;
    [[nodiscard]] float getMax() const;

    [[nodiscard]] float getFactor() const;
    [[nodiscard]] float getOffset() const;
    [[nodiscard]] uint16_t getADC() const;

    [[nodiscard]] uint8_t getAge() const;

    void setValue(const float newValue); 
    void setStatus(const Status s);
    void SetAge(uint8_t a);
    void init(const float value, const float PMax, const float DMax, const float Max, const float  PMin, const float  DMin, const float  Min);
    [[nodiscard]] std::string getValidationLabels(Status s) const;
};