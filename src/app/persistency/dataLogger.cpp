#include "/home/felipec/carpeta/hitov/src/app/persistency/dataLogger.hpp"
//#include "/home/felipec/carpeta/hitov/src/app/display/dashboard.hpp"
#include "/home/felipec/carpeta/hitov/tools/crc/crc-8.hpp"
#include <chrono>
#include <iostream>
#include <iomanip>
#include <filesystem>
#include <cstring>

Logger::Logger(const std::string& fileName) {
    format = formatValidation(fileName);
    if (format == Format::CSV) {
        file.open(fileName, std::ios::out);
    } else if (format == Format::FC_Binary){
        file.open(fileName, std::ios::out | std::ios::binary);
    } else {
        std::cerr << "File format invalid\n";
    }
    if (!file.is_open()) {
        std::cerr << "Error al abrir el archivo log\n";
        return;
    }
    if (format == Format::CSV) {
        file << "timestamp_ms,cycle,speed,rpm,Throttle,Brake,Engine Temp,"
                << "Motor Temp,Oil pressure,Fuel Level,Fuel Consumption,Instant Consumption,"
                << "Inverter Temp,Battery LV,Battery HV,SOC,Battery HV Temp,estado_ecu\n";
    } else if (format == Format::FC_Binary){
        const char FCID[4] = {'F', 'C', '0', '1'};
        file.write(FCID, sizeof(FCID));
    }else{std::cerr << "Error de formato\n";}
}

Logger::~Logger() {
    if (file.is_open()) {
        file.close();
    }
}

Format Logger::formatValidation(const std::string& fileName) {
    std::string ext = std::filesystem::path(fileName).extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return std::tolower(c); });
    if (ext == ".csv"){
        return Format::CSV;
    }
    else if (ext == ".fc"){
        return Format::FC_Binary;
    }else{
        std::cerr << "Invalid extension " << ext ;
        return Format::INVALID;
    }
}

void Logger::fileWriter(ECUGateway& gateway, const ECUControl& control) {
    if (!file.is_open()) {
        return;
    }
    auto ahora = std::chrono::system_clock::now();
    int64_t timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(ahora.time_since_epoch()).count();
    if (format == Format::CSV) {
        CSVWrite(gateway, control, timestamp);
    } else {
        FCWrite(gateway, control, timestamp);
    }
}

void Logger::CSVWrite(ECUGateway& gateway, const ECUControl& control, int64_t timestamp) {
    //Dashboard dashboard_;
    std::vector<Sensor*> sensores = gateway.getSensors();

    file << timestamp << "," << gateway.getcycle() << ",";

    std::for_each(sensores.begin(), sensores.end(), [this](const Sensor* sensor) {
        file << Scaling::raw2real_value(sensor->getValue(),sensor->getOffset(), sensor->getFactor(),sensor->getPhiMin(), sensor->getPhiMax())  << ","; //<< std::fixed << std::setprecision(4)
    });

    file << control.getStateLabel(control.getState()) << "\n";
}

void Logger::FCWrite(ECUGateway& gateway, const ECUControl& control, int64_t timestamp) {
    const auto& sensores = gateway.getSensors();
    std::vector<uint8_t> payload; // buffer de datos
    payload.reserve(sizeof(int64_t) + sizeof(int32_t) + sizeof(uint16_t) + sensores.size() * sizeof(uint16_t) + sizeof(uint8_t));

    serializer(payload, timestamp);
    serializer(payload, static_cast<int32_t>(gateway.getcycle()));
    serializer(payload, static_cast<uint16_t>(sensores.size()));

    for (const auto& sensor : sensores) {
        serializer(payload, sensor->getValue());
    }

    uint8_t estado = static_cast<uint8_t>(control.getState());
    serializer(payload, estado);

    uint8_t crc = CRC::crc_check_byte_byte(payload);

    uint16_t sync = 0xAA55;
    uint32_t longitud = static_cast<uint32_t>(payload.size());

    file.write(reinterpret_cast<const char*>(&sync), sizeof(sync));
    file.write(reinterpret_cast<const char*>(&longitud), sizeof(longitud));
    file.write(reinterpret_cast<const char*>(payload.data()), payload.size());
    file.write(reinterpret_cast<const char*>(&crc), sizeof(crc));
}

bool Logger::FC_Header_Check(const std::string& fileName) {
    if (formatValidation(fileName) != Format::FC_Binary) {
        return false;
    }

    std::ifstream input(fileName, std::ios::in | std::ios::binary);
    if (!input.is_open()) {
        return false;
    }

    char magic[4];
    input.read(magic, sizeof(magic));
    if (input.gcount() != 4 || std::strncmp(magic, "FC01", 4) != 0) {
        std::cerr << "Cabecera .fc invalida.\n";
        return false;
    }

    size_t trama = 0;
    while (input.peek() != EOF) {
        uint16_t sync = 0;
        uint32_t longitud = 0;

        input.read(reinterpret_cast<char*>(&sync), sizeof(sync));
        input.read(reinterpret_cast<char*>(&longitud), sizeof(longitud));

        if (!input || sync != 0xAA55) {
            std::cerr << "Error de sincronizacion en trama #" << trama << "\n";
            return false;
        }

        std::vector<uint8_t> payload(longitud);
        input.read(reinterpret_cast<char*>(payload.data()), longitud);

        uint8_t crcGuardado = 0;
        input.read(reinterpret_cast<char*>(&crcGuardado), sizeof(crcGuardado));

        if (!input) {
            std::cerr << "Trama #" << trama << " truncada.\n";
            return false;
        }

        if (CRC::crc_check_byte_byte(payload) != crcGuardado) {
            std::cerr << "CRC8 corrupto en trama #" << trama << "\n";
            return false;
        }
        ++trama;
    }

    return true;
}
/*
void Logger::registrar(const ECUControl& control, int cycle)
{
    Dashboard dashboard_;
    if(!file.is_open()){
        return;
    }
    auto ahora = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(ahora.time_since_epoch()).count();
    const auto& sensores = control.getSensors();
   
    file << timestamp << "," 
            << cycle << ",";


    std::for_each(sensores.begin(), sensores.end(), [this](const Sensor& sensor){
            file << std::fixed << std::setprecision(2) << sensor.obtenerValor() << ",";
        }
    );

    file << dashboard_.obtenerNombreEstado(ecu.obtenerEstado()) << "\n";
}
*/