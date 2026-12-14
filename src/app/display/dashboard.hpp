#pragma once
#include <atomic>
#include <mutex>
#include <ftxui/component/screen_interactive.hpp>
#include "ecuControl.hpp"
#include "ecuGateway.hpp"
#include <chrono>
#include <format>
#include <ranges>
#include <vector>
#include <cmath>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>

class Dashboard {
public:
    Dashboard(ECUControl& control, ECUGateway& gateway, std::mutex& mtx, std::atomic<bool>& running);
    ~Dashboard();
    void postUpdate();
    void renderLoop();
private:
    ECUControl& ecuControl;
    ECUGateway& ecuGateway;
    std::mutex& dataMutex;
    std::atomic<bool>& isRunning;
    ftxui::ScreenInteractive screen;
};