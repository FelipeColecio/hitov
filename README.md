# ATA Hito V

## Version 1.0 Contribuidores:
### Carlos Caravantes:
>
>**Clase Sensor ->** `Sensor.hpp`\
>Modificaciones a `vehicleSimulator.cpp`

### Fernando Gutiérrez Herrera: 

>**Clase ECUGateway ->** `ecuGateway.hpp`  `ecuGateway.cpp`\
>`Modificaciones a ecu.cpp`

### Luis Felipe Colecio Yerena: 

>**Clase Vehicle Simulator ->** `vehicleSimulator.hpp` `vehicleSimulator.cpp`\
> Modificaciones a `CMakeList.txt`

Mikel Pérez: 

>**Clase ECUControl ->** `ecu.hpp` `ecu.cpp` \
>**Clase Dashboard ->** `dashboard.hpp` `dashboard.cpp`\
>`CMakeList.txt`

#### Version 2.0 Contribuidores:
Luis Felipe Colecio Yerena: 
>
>- Refactorización de Sensor
>- Refactorización de vehicle simulator
>- Refactorización de ECU Gateway
>- Refactorización de ECU Control
>- Refactorización de Dashboard
>- Adicción de clase **Logger** con `logger.hpp` y `logger.cpp` 
>- Refactorización de main
>- Refactorización de CMakeList.txt
>- Adicción de test de integración
>   - `gateway_Sensor_vehicleSimulator.cpp`
>   - `Control_Gateway_keyboard.cpp`
>- Adicción de test unitarios
>   - `ControlValidation.cpp`
>   - `DataLoggerValidation.cpp`
>   - `GatewayValidation.cpp`
>   - `keyboardCharDetection.cpp`
>   - `SensorLimitsTest.cpp`
>   - `VehicleSimulatorValuesGeneration.cpp`
>- Adicción de tools para escalamiento y crc
>   - `crc-8.hpp`
>   - `scaling.hpp`
>   - `KB_Detection.hpp`
>   - `KB_Detection.cpp`

El proyeto se compone de 6 clases principales, un archivo main para el funcionamiento principal, dos pruebas de integración, 6 pruebas unitarias para el funcionamiento de las clases, generación de valores y validacion de rangos, y 3 herramientas para almacenamiento de valor raw, para lectura de teclado (No usada en la versión final por conflictos con dashboard) y calculo de crc.

El arbol de proyecto es el siguiente:
```text
hitov/
├── src/app/
│   ├── display/
│   │   ├── dashboard.cpp
│   │   └── dashboard.hpp
│   ├── ecu/
│   │   ├── ecuControl.cpp
│   │   ├── ecuControl.hpp
│   │   ├── ecuGateway.cpp
│   │   └── ecuGateway.cpp
│   ├── main/
│   │   └── main.cpp
│   ├── persistency/
│   │   ├── dataLogger.cpp
│   │   └── dataLogger.hpp
│   └── vehicleSimulator/
│       ├── sensor.cpp
│       ├── sensor.hpp
│       ├── vehicleSimulator.cpp
│       └── vehicleSimulator.cpp
├── test/
│   ├── integrationTest
│   │   ├── Control_Gateway_keyboard.cpp
│   │   └── gateway_Sensor_vehicleSimulator.cpp
│   └── unitTest
│   │   ├── ControlValidation.cpp
│   │   ├── DataLoggerValidation.cpp
│   │   ├── GatewayValidation.cpp
│   │   ├── keyboardCharDetection.cpp
│   │   ├── sensorLimitsTest.cpp
│   │   └── VehicleSimulatorValuesGeneration.hpp
├── tools/
│   ├── crc/
│   │   └── crc-8.hpp
│   ├── keboard/
│   │   ├── KB_Detection.cpp
│   │   └── KB_Detection.hpp
│   └── scaling
│       └── scaling.cpp
└── CMakeList.txt
```
# 1. Clase sensor
La clase sensor se encarga de encapsular los limites fisicos del sensor los limites de degradación y de operación, lectura del sensor, nombre, unidades, estatus y vigencia del sensor. El siguiente diagrama UML muestra los atributos y metodos de la clase sensor:
```mermaid
classDiagram
    direction LR

    class Status {
        <<enumeration>>
        VALID = 0
        INVALID = 1
        MISSING = 2
    }

    class Sensor {
        -uint16_t id, value, adcMax
        -std::string_view name, units
        -Status status
        -uint8_t age
        -float phisicalMin, phisicalMax
        -float degradedMin, degradedMax
        -float min, max
        -float factor, offset

        +Sensor(id, name, units, adcM = 4095)
        +init(val, PMax, DMax, Max, PMin, DMin, Min) void
        +setValue(float newValue) void
        +setStatus(Status s) void
        +SetAge(uint8_t a) void
        +getValidationLabels(Status s) string
        +getters() const : id, name, units, status, value, limits, scaling, age
    }

    Status --* Sensor : status
```

# 2. Clase vehicleSimulator
La clase vehicle simulator se encarga de generar de manera Pseudoaleatoria valores para los sensores:

|Rango operativo     |   Sensor|
|--------------------|-----------------------------------|
|[0 - 270 km/h]      |   Velocidad|
|[800 - 5000 rpm]    |   RPM |
|[0 - 100 %]         |   Acelerador|
|[0 - 100 %]         |   freno|
|[0 - ∞? km]         |   distancia |
|[0 - 30 L/100km]    |   rendimiento instantaneo|
|[0 - 30 L/100km]    |   rendimiento promedio|
|[0 - 100 %]         |   nivel de combustible|
|[-20 a 120 °C]      |   Temperatura de motor de combustion|
|[-20 a 120 °C]      |   Temperatura de motor electrico|
|[-20 a 120 °C]      |   Temperatura de driver inversor para el motor electrico|
|[2 - 4 BAR]         |   Presion de aceite|
|[10.5 - 14.5 V]     |   Voltaje de batería de bajo voltaje (12V) para sistema de iluminacion e infoentretenimiento|
|[42 - 54 V]         |   Voltaje de batería de alto voltaje (48V) para sistema de traccion del motr electrico|
|[0 - 100 %]         |   Estado de carga de la batería (SoC) proximamente otros estados (SoX)|
|[-20 a 60 °C]       |   Temperatura de la batería (otra variable critica en vehiculos electricos e híbridos)|
|[0 - 6]             |   La marcha de la caja de cambios y su relacion de transmisión (0->N, 6->R)|

Todos los sensores son una propiedad privada de la clase y cada una tiene su funcion getter. El siguiente diagrama UML muestra las propiedades y funciones de la clase:

```mermaid
classDiagram
    direction LR
    class VehicleSimulator {
        -std::mt19937 generator
        -std::normal_distribution~float~ noise
        -std::uniform_int_distribution~int~ ralentiNoise
        -std::uniform_real_distribution~float~ simulatedDriver
        -int gear
        -float acceleration, speed, rpm throttle, brake
        -float instantConsumption, fuelConsumption, efficiency
        -float engineTemperature, MotorTemperature, inverterTemperature
        -float oilPressure, fuelLevel
        -float batteryVoltageLV, batteryVoltageHV
        -float batterySOC, batteryTemperatureHV
        -bool alternatorFault

        +VehicleSimulator(unsigned int seed)
        +update(std::chrono::milliseconds time) void
        +getSensors() std::vector~float~
        +getters() const : traction, temperatures, fluids, battery_LV, battery_HV
    }
```

# 3. Clase ECUGateway

La clase se encarga crear los sensores agrupandolos en un vector y actualizar los valores de cada 
sensor mediante el simulador de vehiculo y detectar si es fisicamente posible para ser valido  y enviar los valores al ECU Control. La clase contiene las funciones para actualizar sensores directo desde la referencia o pasando un vector con los sensores obtener los sensores y la referencia del vehiculo generador de valores y obtener el ciclo en el que se encuentra. El siguiente diagrama UML muestra su composicion genereal:

```mermaid
classDiagram
    direction LR

    class ECUGateway {
        -VehicleSimulator& car
        -uint32_t cycle
        -std::vector~Sensor*~ sensors
        -Sensor speed, rpm, throttle, brake, gear
        -Sensor engineTemperature, electricMotorTemperature, inverterTemperature
        -Sensor oilPressure, fuelLevel, fuelConsumption, instantConsumption
        -Sensor batteryVoltageLV, batteryVoltageHV, batterySOC, batteryTemperatureHV

        +ECUGateway(VehicleSimulator& sim)
        +updateSensors() void
        +updateSensors(std::vector~float~ sens) void
        +validate() void
        +getSensors() std::vector~Sensor*~
        +getSimulator() VehicleSimulator*
        +getcycle() uint32_t
    }

    ECUGateway o-- VehicleSimulator : car (ref)
    ECUGateway *-- "16" Sensor : Maneja sensores
```

# 4. Clase ECUControl

Se encarga de los cambios de estado, realizar un selftest al encender el vehiculo verificar que los sensores esten en rangos operacionales o en degradado, si la velocidad y rpm son consistentes, si los rpm y el acelerador son consistentes. En caso que las temperaturas de los motores electrico, de combustión interna, del inversor o de la batería, o la presión de aceite, el soc de la batería de alto voltaje o el nivel de gasolina esten fuera de rango el ecu control pasa a safe state donde se mantiene hasta apagar el vehiculo o terminar la simulación. El diagrama UML describe de manera general la clase ECU Control:
ECUGateway

```mermaid
classDiagram
    direction LR

    class ECUState {
        <<enumeration>>
        OFF = 0
        INIT = 1
        SELF_TEST = 2
        OPERATIONAL = 3
        DEGRADED = 4
        SAFE_STATE = 5
        SHUTDOWN = 6
    }

    class ECUControl {
        -ECUState state
        -ECUGateway& gateway
        -std::vector~Sensor*~ sensores
        -std::chrono::steady_clock::time_point selfTestStart

        +ECUControl(ECUGateway& gateway)
        +powerOn() void
        +selfTest() void
        +update() void
        +evaluateState() void
        +safeState() void
        +shutdown() void
        +validate() void
        +validate(std::vector~Sensor*~ sens) void
        +warningCondition(std::vector~Sensor*~& sens) bool
        +criticalCondition(std::vector~Sensor*~& sens) bool
        +warningCount(std::vector~Sensor*~& s) int
        +inconsistentMotion(std::vector~Sensor*~& s) bool
        +inconsistentThrottle(std::vector~Sensor*~& s) bool
        +searchSensor(const std::vector~Sensor*~& s, const std::string& nombre) Sensor*
        +getState() ECUState
        +getStateLabel(ECUState s) std::string
        +setSensors(std::vector~Sensor*~) void
        +getSensors() std::vector~Sensor*~
    }

    ECUState --* ECUControl : state
    ECUControl o-- ECUGateway : gateway (ref)
    ECUControl o-- "*" Sensor : monitorea
```

# 5. Clase Dashboard

Se encarga de mostrar por consola con la validadción del gateway y el estado de ecu control y renderiza un pequeño menu interactivo en el cual se simula el encendido y apagado del vehiculo y mientras esta encendido muestra los sensores con unidades su validación con una barra indicadora. También se encarga de manejar la entrada de datos desde el teclado como eventos para apagar o encender el vehiculo así como para terminar la simulación.

```mermaid
classDiagram
    direction LR

    class Dashboard {
        -ECUControl& ecuControl
        -ECUGateway& ecuGateway
        -std::mutex& dataMutex
        -std::atomic~bool~& isRunning
        -ftxui::ScreenInteractive screen

        +Dashboard(ECUControl& control, ECUGateway& gateway, std::mutex& mtx, std::atomic~bool~& running)
        +~Dashboard()
        +postUpdate() void
        +renderLoop() void
    }

    Dashboard o-- ECUControl : ecuControl (ref)
    Dashboard o-- ECUGateway : ecuGateway (ref)
```

# 6. Clase DataLogger
DAta logger se encarga de almacenar los datos recibidos de los sensores en gateway asi como su ciclo y validez, el estado de ecu control y lo guarda en un archivo CSV o binario.

```mermaid
classDiagram
    direction LR

    class Format {
        <<enumeration>>
        CSV
        FC_Binary
        INVALID
    }

    class Logger {
        -std::ofstream file
        -Format format

        +Logger(const std::string& fileName)
        +~Logger()
        +fileWriter(ECUGateway& gateway, const ECUControl& control) void
        +FC_Header_Check(const std::string& nombreArchivo)$ bool

        -CSVWrite(ECUGateway& gateway, const ECUControl& control, int64_t timestamp) void
        -FCWrite(ECUGateway& gateway, const ECUControl& control, int64_t timestamp) void
        -formatValidation(const std::string& fileName)$ Format
        -serializer~T~(std::vector~uint8_t~& buffer, const T& value)$ void
    }

    Format --* Logger : format
    Logger ..> ECUGateway : lee sensores
    Logger ..> ECUControl : lee estado
```

# 7. Comunicación

Para la comunicación se empleará comunicación CAN mediante una clase que sirva como bus can recibiendo el id del sensor que se quiere comunicar y teniendo una prioridad por el id más bajo, pasando la información entre ECUGateway y ECUControl, entre ECUControl y ECUGateway hacia dashboard. Posteriormente se realizaran dos ejecutables uno para gateway, Sensores y vehicle simulator y otro para ecuControl, sensores y dasboard con comunicación CAN entre ambos ejecutables.

```mermaid
graph LR
    SensorG --> ECU_Gateway[ECU Gateway]
    Vehicle_Simulator[Vehicle Simulator] --> ECU_Gateway
    ECU_Gateway --> CAN_A[CAN A]
    CAN_B[CAN B] --> ECU_Control[ECU Control]
    CAN_A <--> CAN_B
    SensorC --> ECU_Control
    ECU_Control --> Dashboard
    ECU_Control --> Data[Data Logger]
```

# 8. Maquina de estados de ECUControl

```mermaid
graph LR
    OFF --> |Se enciende el vehiculo| INIT
    INIT --> |Se inician los recursos y se prueba el sistema| SelfTest[Self Test]
    SelfTest --> |Sensores validos| Operational
    SelfTest --> |3 o más sensores no validos o sin actualizar| Degraded
    SelfTest -->|Sensores criticos fuera de rango| Safe[Safe State]
    Operational --> |Sensores no validos, señal perdida o fuera de rango| Degraded
    Operational --> |Sensores criticos fuera de rango o señal perdida| Safe
    Degraded --> |Recuperación de señales| Operational
    Degraded --> |Sensores empeoran o sensores criticos fuera de rango| Safe
    Safe --> Shutdown
    Operational --> |Se apaga el vehiculo| Shutdown
    Degraded --> |Se apaga el vehiculo| Shutdown
    Shutdown --> OFF
```

Como interactuan las clases a nivel sistema C4 se muestra en el siguiente diagrama

```mermaid
graph TD
    Sensor --> ECU_Gateway[ECU Gateway]
    Vehicle_Simulator[Vehicle Simulator] --> ECU_Gateway
    ECU_Gateway --> ECU_Control[ECU Control]
    ECU_Control --> Dashboard
    ECU_Control --> Data[Data Logger]
```

El flujo del main son dos hilos de ejecución como se muestra en el sigueinte diagrama:

```mermaid
flowchart TB
    Start(["Inicio: main()"]) --> Init["Inicializar turnOn = true, dataMutex<br/>Instanciar car, gateway, control, dashboard"]
    Init --> Fork{{"Lanzar hilos concurrentes"}}

    %% HILO PRINCIPAL (UI)
    subgraph MainThread ["Hilo Principal (UI - FTXUI)"]
        direction TB
        UI_Loop["dashboard.renderLoop()<br/>(Bloqueante hasta salir de UI)"]
        UI_Stop["turnOn = false"]
        UI_Loop --> UI_Stop
    end

    %% HILO DE SIMULACIÓN
    subgraph SimThread ["Hilo Secundario: simThread (Ciclo 100 ms)"]
        direction TB
        S_Init["Abrir loggers: ecu.csv y ecu.fc<br/>Inicializar temporizadores y prevState = OFF"]
        S_While{"¿turnOn == true?"}

        subgraph MutexSection ["🔒 Sección Crítica (lock_guard dataMutex)"]
            direction TB
            Eval["control.evaluateState()<br/>Obtener state actual"]
            CheckOp{"¿Transición a<br/>OPERATIONAL?"}
            ResetStart["start = now"]
            CheckSelf{"¿state == SELF_TEST?"}
            TimerSelf["Contar testElapsed<br/>(Reset a los >= 5s)"]
            CheckActive{"¿OPERATIONAL, DEGRADED<br/>o SAFE_STATE?"}
            RunCycle["elapsed = now - start<br/>car.update(elapsed)<br/>control.update()<br/>filecsv / fileb .fileWriter()"]

            Eval --> CheckOp
            CheckOp -->|Sí| ResetStart --> CheckSelf
            CheckOp -->|No| CheckSelf
            CheckSelf -->|Sí| TimerSelf --> CheckActive
            CheckSelf -->|No| CheckActive
            CheckActive -->|Sí| RunCycle
        end

        PostUI["dashboard.postUpdate()"]
        Sleep["sleep_until(now + 100 ms)"]
        S_End(["Fin simThread"])

        S_Init --> S_While
        S_While -->|Sí| Eval
        CheckActive -->|No| PostUI
        RunCycle --> PostUI
        PostUI --> Sleep --> S_While
        S_While -->|No| S_End
    end

    Fork --> UI_Loop
    Fork --> S_Init

    UI_Stop -.->|Señal atómica| S_While
    UI_Stop --> Join["simThread.join()"]
    S_End --> Join
    Join --> End(["return 0"])
```
# 9. Compilación y ejecución del proyecto con CMkae y CTEst

Para realizar la compilación con CMake en la carpeta raiz del proyecto se pone en la terminal:

bash 
________________________________________________
```
usr@debian:~/project$ cmake -S . -B build 
```
________________________________________________

Este comando configurará y creará la receta que usara makefile dentro de la carpeta build. 
Para compilar el proyecto se ejecuta el siguiente comando:

bash
________________________________________________
```
usr@debian:~/project$ cmake --build build 
```
________________________________________________

Alternativamente se puede ejecutar directamente el archivo makefile dentro de la carpeta build 
ejecutar el comando make..

bash 
________________________________________________
```
usr@debian:~/project/build$ make 
```
________________________________________________


Para ejecutar el simulador se ejecuta el siguiente comando:

bash
________________________________________________
```
usr@debian:~/project/build$ ./bin/hito_v_bin
```
________________________________________________

Alternativamente se puede ejecutar desde la carpeta raiz del proyecto mediante el comando:

bash
________________________________________________
```
usr@debian:~/project$ ./build/bin/hito_v_bin 
```
________________________________________________


Si todo se realizó correctamente de mostrará el siguiete dashboard:

![Start](src/img/StartMenu.png "Vista de inicio del sistema ")

Al presionar 'S', 's', enter o espacio inicia el selftest:

![SelfTest](src/img/SelfTest.png "Vista de selfTest")

Despues de unos segundos se muestra la pantalla de dashboard con los sensores una barra indicadora unidades y su validez:
![DashboardO](src/img/Operational.png "Vista de dashboard")
![DashboardD](src/img/Degraded.png "Vista de dashboard")

Para ejecutar el las pruebas de  ejecuta el siguiente comando:

bash
________________________________________________
```
usr@debian:~/project$ ctest --test-dir build --output-on-failure
```
________________________________________________

Si los test pasaron se muestra:

![PassedTests](src/img/PassTests.png "Vista de pruebas pasadas")

En caso que uno o más test fallen se muestra:

![FailTest](src/img/FailTest.png "Vista de prueba fallida")

# Pruebas ejecutadas individualmente 

## Pruebas de integración
### Test 1
Codigo de compilación:
```
g++ -std=c++20 src/app/vehicleSimulator/vehicleSimulator.cpp src/app/vehicleSimulator/sensor.cpp src/app/ecu/ecuGateway.cpp src/app/ecu/ecuControl.cpp tools/keyboard/KB_Detection.cpp test/IntegrationTest/Control_Gateway_keyboard.cpp -o Test1
```
Salida esperada:
```Text
========= SISTEMA ECU APAGADO =========

 [S / ENTER] Encender   [Q / ESC] Salir

 Al entrar al sistema con s:

=================  Sensores  ====================
                Sensor     Value    Units  Status
                 Speed      3.92     km/h    VALID
                   RPM   1247.60      RPM    VALID
              Throttle      5.74        %    VALID
                 Brake     -0.01        %    VALID
                  Gear      1.00     Gear    VALID
           Engine Temp     37.08        C    VALID
            Motor Temp     33.34        C    VALID
          Oil Pressure      2.80      BAR    VALID
            Fuel Level     39.98        L    VALID
      Fuel Consumption      0.01        L    VALID
   Instant Consumption     29.99  L/100km    VALID
         Inverter Temp     52.32        C    VALID
    Battery Voltage LV     13.00        V    VALID
    Battery Voltage HV     47.75        V    VALID
           Battery SOC     75.85        %    VALID
       Battery HV Temp     33.01        C    VALID
Cycle: 30
==================================================
===================  Control  ====================
```

### Test 2
Codigo de compilación:
```
g++ -std=c++20 src/app/vehicleSimulator/vehicleSimulator.cpp src/app/vehicleSimulator/sensor.cpp src/app/ecu/ecuGateway.cpp test/IntegrationTest/gateway_Sensor_vehicleSimulator.cpp -o Test2
```
Salida esperada:
```Text
=================  Sensores  ====================
                Sensor     Value    Units  Status
                 Speed     17.60     km/h    VALID
                   RPM   3163.70      RPM    VALID
              Throttle     -0.01        %    VALID
                 Brake      9.23        %    VALID
                  Gear      1.00     Gear    VALID
           Engine Temp     74.71        C    VALID
            Motor Temp     55.69        C    VALID
          Oil Pressure      3.31      BAR    VALID
            Fuel Level     39.72        L    VALID
      Fuel Consumption      0.27        L    VALID
   Instant Consumption      6.53  L/100km    VALID
         Inverter Temp     83.14        C    VALID
    Battery Voltage LV     13.01        V    VALID
    Battery Voltage HV     46.77        V    VALID
           Battery SOC     58.93        %    VALID
       Battery HV Temp     46.99        C    VALID
Cycle: 42
==================================================
```
### Test 3
Codigo de compilación:
```
g++ -std=c++20 src/app/vehicleSimulator/vehicleSimulator.cpp src/app/vehicleSimulator/sensor.cpp src/app/ecu/ecuGateway.cpp src/app/ecu/ecuControl.cpp test/unitTest/ControlValidation.cpp -o Test3
```

Salida esperada:

Test Control sensors limits validation   ->   TEST PASSED!\
Test Gateway sensors age validation      ->   TEST PASSED!

### Test 4
Codigo de compilación:
```
g++ -std=c++20 src/app/vehicleSimulator/vehicleSimulator.cpp src/app/vehicleSimulator/sensor.cpp src/app/ecu/ecuGateway.cpp src/app/ecu/ecuControl.cpp src/app/persistency/dataLogger.cpp test/unitTest/DataLoggerValidation.cpp -o Test4
```

Salida esperada:

CSV file size: 1010 Bytes, total write time: 213 us
Binary file size: 274 Bytes, total write time: 62 us
OPEN CSV Test         ->    PASSED!
CSV header Test       ->    PASSED!
CSV integrity Test    ->   PASSED!
Binary header Test    ->    PASSED!

### Test 5
Codigo de compilación:
```
g++ -std=c++20 src/app/vehicleSimulator/vehicleSimulator.cpp src/app/vehicleSimulator/sensor.cpp src/app/ecu/ecuGateway.cpp test/unitTest/GatewayValidation.cpp -o Test5
```

Salida esperada:

Test Gateway sensors limits validation   ->   TEST PASSED!
Test Gateway sensors age validation      ->   TEST PASSED!

### Test 6
Codigo de compilación:
```
g++ -std=c++20 tools/keyboard/KB_Detection.cpp test/unitTest/keyboardCharDetection.cpp -o Test6
```

Salida esperada:

keyboard detection test  ->  PASSED!

### Test 7
Codigo de compilación:
```
g++ -std=c++20 src/app/vehicleSimulator/sensor.cpp test/unitTest/SensorsLimitsTest.cpp 
-o Test7
```

Salida esperada:

Sensor Limits -> TEST PASSED

### Test 8
Codigo de compilación:
```
g++ -std=c++20 src/app/vehicleSimulator/vehicleSimulator.cpp test/unitTest/VehicleSimulatorValuesGeneration.cpp -o Test8
```

Salida esperada:

```text
================================================================================
                  Speed:    32.19 km/h
                   RPM:      3113 RPM
           Transmission:        2 
               Distance:     0.44 km
            Performance:    23.97 L/100km
    Instant performance:    16.55 L/100km
     Engine Temperature:    66.80 °C
      Motor Temperature:    46.52 °C
           Oil Pressure:     3.32 BAR
   Inverter Temperature:    73.57 °C
  Battery voltage (12V):    12.96 V
  Battery voltage (48V):    47.20 V
            Battery SoC:    66.20 %
    Battery Temperature:    48.39 °C

================================================================================

                  Brake:     0.00 %
              Throttle:     21.19 %
            Fuel Gauge:     39.89 %
            ```
