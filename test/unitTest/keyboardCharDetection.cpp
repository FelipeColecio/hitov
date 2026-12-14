#include <iostream>
#include <cassert>
#include <chrono>
#include <thread>
#include <cmath>
#include "/home/felipec/carpeta/hitov/tools/keyboard/KB_Detection.hpp"
/*
void renderMenu() {
    using namespace std::chrono;
    auto now = duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
    double wave = (std::sin(now / 400.0) + 1.0) / 2.0; // https://www.youtube.com/watch?v=eRVRioN4GwA
    int brightness = static_cast<int>(150 + wave * 105); // for spark the menu (works better over 140 up to 255 for RGB)
    system("clear");
    std::cout << "\033[?25l";
    std::cout << "    ========== SISTEMA ECU APAGADO ==========\n\n";
    std::cout << "\033[38;2;" << brightness << ";" << brightness << ";" << brightness << "m"
              << "[S / ENTER] Encender   [O] Apagar   [Q / ESC] Salir"
              << "\033[0m\n" << std::flush;
}
*/
int main(){
    int tuberia[2];
    pipe(tuberia);
    KeyBoardDetector kbd(tuberia[0]);
    //KeyBoardDetector kbd;
    assert(kbd.keyPoll() == KeyAction::NONE);
    write(tuberia[1], "s", 1);
    assert(kbd.keyPoll() == KeyAction::START);
    write(tuberia[1], "S", 1);
    assert(kbd.keyPoll() == KeyAction::START);
    write(tuberia[1], "\n", 1);
    assert(kbd.keyPoll() == KeyAction::START);
    write(tuberia[1], "o", 1);
    assert(kbd.keyPoll() == KeyAction::OFF);
    write(tuberia[1], "O", 1);
    assert(kbd.keyPoll() == KeyAction::OFF);
    write(tuberia[1], "q", 1);
    assert(kbd.keyPoll() == KeyAction::QUIT);
    write(tuberia[1], "Q", 1);
    assert(kbd.keyPoll() == KeyAction::QUIT);
    write(tuberia[1], "\033", 1);
    assert(kbd.keyPoll() == KeyAction::QUIT);
    write(tuberia[1], "\033[A", 3);
    assert(kbd.keyPoll() == KeyAction::NONE);
    std::cout << "keyboard detection test  ->  PASSED!\n";
    close(tuberia[0]);
    close(tuberia[1]);
    
    /*
    while(true){
        KeyAction action = kbd.keyPoll();
        if(action == KeyAction::QUIT){
            system("clear");
            for (int i = 5; i > 0; i--){
                std::cout << "\rExit simulation in ... " << i << std::flush;
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
            system("clear");
            std::cout << "Simulación terminada\n" << std::flush;
            break;
        }
        if( action == KeyAction::START ){
            system("clear");
            std::cout << "\rVehicle on" << std::flush;
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
        if( action == KeyAction::OFF){
            system("clear");
            std::cout << "\rVehicle off" << std::flush;
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
        if( action == KeyAction::NONE){
            renderMenu();
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }
        std::cout << "programa funcionando" << std::flush;
    }
    */
    
    return 0;
}