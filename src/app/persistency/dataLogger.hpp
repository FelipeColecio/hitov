#pragma once 

#include "/home/felipec/carpeta/hitov/src/app/ecu/ecuControl.hpp"
#include <string>
#include <fstream>

enum class Format: uint8_t{
    CSV,
    FC_Binary,
    INVALID
};

class Logger{
    private:
        std::ofstream file;
        Format format;

        void CSVWrite(ECUGateway& gateway, const ECUControl& control, int64_t timestamp);
        void FCWrite(ECUGateway& gateway, const ECUControl& control, int64_t timestamp);

        static Format formatValidation(const std::string& fileName);

        template <typename T>
        static void serializer(std::vector<uint8_t>& buffer, const T& value) {
            const auto* bytes = reinterpret_cast<const uint8_t*>(&value);
            buffer.insert(buffer.end(), bytes, bytes + sizeof(T));
        }
    public:
        Logger(const std::string& fileName);
        ~Logger();
        void fileWriter(ECUGateway& gateway, const ECUControl& control);
        static bool FC_Header_Check(const std::string& nombreArchivo);
};