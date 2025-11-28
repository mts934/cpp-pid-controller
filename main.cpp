#include <iostream>
#include <thread>
#include <chrono>
#include <gpiod.hpp>

int main() {
    gpiod::chip chip("gpiochip0");

    std::cout << "Connected to: " << chip.name() << " - " << chip.label() << std::endl;

    gpiod::line led_line = chip.get_line(17);

    gpiod::line_request request;
    request.consumer = "my_blink_test";
    request.request_type = gpiod::line_request::DIRECTION_OUTPUT;

    led_line.request(request);

    std::cout << "Starting Blink Loop... (Ctrl+C to stop)" << std::endl;

    while (true) {

        led_line.set_value(1);

        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        led_line.set_value(0);

        std::this_thread::sleep_for(std::chrono::milliseconds(500));

    }

    return 0;
}