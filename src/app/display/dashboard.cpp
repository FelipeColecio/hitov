#include "dashboard.hpp"

Dashboard::Dashboard(ECUControl& control, ECUGateway& gateway, std::mutex& mtx, std::atomic<bool>& running): 
    ecuControl(control), ecuGateway(gateway), dataMutex(mtx), isRunning(running),
    screen(ftxui::ScreenInteractive::FullscreenAlternateScreen()) {}

Dashboard::~Dashboard() { screen.Exit(); }   

void Dashboard::postUpdate() { screen.PostEvent(ftxui::Event::Custom);}

void Dashboard::renderLoop() {
    auto renderer = ftxui::Renderer([this] {
        std::lock_guard<std::mutex> lock(dataMutex);
        ECUState ecuState = ecuControl.getState();
        if (ecuState == ECUState::OFF || ecuState == ECUState::SHUTDOWN) {
            auto now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
            double wave = (std::sin(now / 400.0) + 1.0) / 2.0;
            uint8_t brightness = static_cast<uint8_t>(120 + wave * 135);
            return ftxui::vbox({ ftxui::filler(),
                ftxui::window(
                    ftxui::text("======== SISTEMA ECU APAGADO ========") | ftxui::bold | ftxui::center,
                    ftxui::vbox({ftxui::text(""),
                        ftxui::text("  [S/ENTER] Encender vehículo    [Q/ESC] Salir  ")
                            | ftxui::color(ftxui::Color::RGB(brightness, brightness, brightness)) | ftxui::center, ftxui::text("")
                    })
                ) | ftxui::borderDouble | ftxui::center, ftxui::filler()
            });
        }
        if (ecuState == ECUState::INIT || ecuState == ECUState::SELF_TEST) {
            auto now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
            float progress = static_cast<float>((now % 2000) / 2000.0);
            return ftxui::vbox({ ftxui::filler(),
                ftxui::window(
                    ftxui::text(" INICIALIZANDO ECU ") | ftxui::bold | ftxui::center,
                    ftxui::vbox({
                        ftxui::text("Self-Test ") | ftxui::center, ftxui::separatorEmpty(),
                        ftxui::gauge(progress) | ftxui::color(ftxui::Color::Grey0),
                    })
                ) | ftxui::borderRounded | ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 55) | ftxui::center, ftxui::filler()
            });
        }
        
        auto sensors = ecuGateway.getSensors() | std::views::transform([](Sensor* sensor) {
            float const value = Scaling::raw2real_value(sensor->getValue(), sensor->getOffset(), 
                                    sensor->getFactor(), sensor->getPhiMin(), sensor->getPhiMax());
            float const min = sensor->getPhiMin();
            float const max = sensor->getPhiMax();
            float const rate = std::clamp((value - min) / (max - min), 0.0f, 1.0f);

            ftxui::Decorator const couleur = ftxui::color([&] {
                return (rate >= 1.0 || rate <= 0.0) ? ftxui::Color::Palette256::Red1
                     : (rate > 0.9 || rate < 0.1)   ? ftxui::Color::Palette256::Yellow1
                                                    : ftxui::Color::Palette256::SeaGreen1;
            }());
            std::string statusLabel = sensor->getValidationLabels(sensor->getStatus());
            return ftxui::hbox({
                ftxui::text(std::format("{:<22}", sensor->getName())),
                ftxui::gauge(rate) | couleur | ftxui::flex,
                ftxui::text(std::format(" {:>7.2f} {}", value, sensor->getUnits())) | couleur,
                ftxui::text(std::format(" [ID:{:>2}] {:>10}", sensor->getId(), statusLabel))
            });
        });

        std::string stateLabel = ecuControl.getStateLabel(ecuState);
        ftxui::Element sensorBox = ftxui::vbox(std::ranges::to<std::vector<ftxui::Element>>(sensors));
        ftxui::Element document = ftxui::vbox({
            sensorBox,
            ftxui::separator(),
            ftxui::hbox({
                ftxui::text(std::format("Cycle: {}", ecuGateway.getcycle())),
                ftxui::filler(),
                ftxui::text(std::format("State: {}", stateLabel)) | ftxui::bold | ftxui::color([&ecuState] {
                    switch (ecuState) {
                        case ECUState::DEGRADED:   return ftxui::Color::Palette256::Yellow1;
                        case ECUState::SAFE_STATE: return ftxui::Color::Palette256::Red1;
                        default:                   return ftxui::Color::Palette256::SeaGreen1;
                    }
                }()),
                ftxui::filler(),
                ftxui::text("[O/E] Apagar  [Q/ESC] Salir") | ftxui::dim
            })
        });

        return ftxui::vbox({ ftxui::filler(),
            ftxui::window(ftxui::text(" ECU VEHICLE DASHBOARD ") | ftxui::bold, document) | 
            ftxui::borderDashed | ftxui::size(ftxui::WIDTH, ftxui::GREATER_THAN, 70) | ftxui::center, ftxui::filler()
        });
    });

    auto component = ftxui::CatchEvent(renderer, [this](ftxui::Event event) {
        std::lock_guard<std::mutex> lock(dataMutex);
        ECUState state = ecuControl.getState();
        if (event == ftxui::Event::Character('q') || event == ftxui::Event::Character('Q') || 
            event == ftxui::Event::Escape) {
            isRunning = false;
            screen.Exit();
            return true;
        }
        if (state == ECUState::OFF &&
           (event == ftxui::Event::Character('s') || event == ftxui::Event::Character('S') || 
            event == ftxui::Event::Return || event == ftxui::Event::Character(' '))) {
            ecuControl.powerOn();
            return true;
        }
        if ((state == ECUState::OPERATIONAL || state == ECUState::DEGRADED || state == ECUState::SAFE_STATE) &&
            (event == ftxui::Event::Character('o') || event == ftxui::Event::Character('O') || 
             event == ftxui::Event::Character('e') || event == ftxui::Event::Character('E'))) {
            ecuControl.shutdown();
            return true;
        }
        return false;
    });
    screen.Loop(component);
}