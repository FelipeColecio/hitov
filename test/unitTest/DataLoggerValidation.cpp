#include "/home/felipec/carpeta/hitov/src/app/persistency/dataLogger.hpp"
#include <thread>
#include <cassert>
#include <sstream>
#include <string>
#include <cstring>
#include <filesystem>

std::vector<std::string> CSVline(const std::string& line) {
    std::vector<std::string> cols;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, ',')) {
        cols.push_back(item);
    }
    return cols;
}

bool stateValid(std::string s){
    return s == "OFF" || s == "init" || s == "self-test" || s == "operational" ||
            s ==  "degraded" || s == "safe state" || s == "shutdown";
}

int main(){
    VehicleSimulator car(12345);
    ECUGateway gateway(car);
    ECUControl control(gateway);
    std::vector<std::vector<float>> filaSensores;
    std::string csvpath = "csvFile.csv";
    std::string binarypath = "bFile.fc";
    int i = 0;
    auto start = std::chrono::steady_clock::now();
    auto actualTime = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(actualTime - start);
    auto startcsv = std::chrono::steady_clock::now();
    auto startbinary = std::chrono::steady_clock::now();
    long long csvtime = 0;
    auto endcsv = std::chrono::steady_clock::now();
    auto endbinary = std::chrono::steady_clock::now();
    long long binarytime = 0;
    int ciclosGuardados = 10;
    {
        //Create csv
        Logger csvFile(csvpath);
        //Create binary
        Logger bFile(binarypath);
        while(gateway.getcycle() < ciclosGuardados){
            filaSensores.push_back(car.getSensors());
            gateway.updateSensors(filaSensores.at(i));
            startcsv = std::chrono::steady_clock::now();
            csvFile.fileWriter(gateway, control);
            endcsv = std::chrono::steady_clock::now();
            csvtime += std::chrono::duration_cast<std::chrono::microseconds>(endcsv- startcsv).count();
            startbinary = std::chrono::steady_clock::now();
            bFile.fileWriter(gateway, control);
            endbinary = std::chrono::steady_clock::now();
            binarytime += std::chrono::duration_cast<std::chrono::microseconds>(endbinary - startbinary).count();
            gateway.validate();
            control.update();
            actualTime = std::chrono::steady_clock::now();
            elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(actualTime - start);
            car.update(elapsed);
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            i++;
        }
    }
    std::cout << "CSV file size: " << std::filesystem::file_size(csvpath) 
                << " Bytes, total write time: " << csvtime << " us" << std::endl;
    std::cout << "Binary file size: " << std::filesystem::file_size(binarypath) 
                << " Bytes, total write time: " << binarytime << " us" << std::endl;
    std::ifstream fileopencsv;
    std::string line;
    std::ifstream fileopenb;
    fileopencsv.open(csvpath);
    fileopenb.open(binarypath, std::ios::in | std::ios::binary);
    assert(fileopencsv.is_open());
    std::cout << "OPEN CSV Test         ->    PASSED!\n";
    assert(std::getline(fileopencsv, line));
    std::vector<std::string> header = CSVline(line);
    assert(header.size() == 18);
    assert(header.at(0) == "timestamp_ms");
    assert(header.at(1) == "cycle");
    assert(header.at(2) == "speed");
    assert(header.at(3) == "rpm");
    assert(header.at(4) == "Throttle");
    assert(header.at(5) == "Brake");
    assert(header.at(6) == "Engine Temp");
    assert(header.at(7) == "Motor Temp");
    assert(header.at(8) == "Oil pressure");
    assert(header.at(9) == "Fuel Level");
    assert(header.at(10) == "Fuel Consumption");
    assert(header.at(11) == "Instant Consumption");
    assert(header.at(12) == "Inverter Temp");
    assert(header.at(13) == "Battery LV");
    assert(header.at(14) == "Battery HV");
    assert(header.at(15) == "SOC");
    assert(header.at(16) == "Battery HV Temp");
    assert(header.at(17) == "estado_ecu");
    std::cout << "CSV header Test       ->    PASSED!\n";
    i=0;
    std::vector<Sensor*> s = gateway.getSensors();
    while(std::getline(fileopencsv,line)){
        std::vector<std::string> row = CSVline(line);
        int64_t timestamp = std::stoll(row.at(0));
        assert(timestamp > 0);
        //assert(std::stoi(row.at(1)) == i+2);
        for(int j = 2 ; j < 18 ; j++){
            float x = std::abs(filaSensores.at(i).at(j-2));
            assert(((std::abs(std::stof(row.at(j)) - x))/s.at(j-2)->getPhiMax())*100 < 0.05f);//0.05f para verificar que sea menor al 5% de error de conversion por ADC
        }
        assert(stateValid(row.at(18)));
        i++;
    }
    std::cout << "CSV integrity Test    ->   PASSED!\n";
    assert(Logger::FC_Header_Check(binarypath));
    std::cout << "Binary header Test    ->    PASSED!\n";
    
    return 0;
}