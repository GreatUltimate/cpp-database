#include "input_buffer.h"
#include <iostream>

void InputBuffer::read_input() {
    if (!std::getline(std::cin, buffer)) {
        if (std::cin.eof()) {
            // Handle EOF (Ctrl+D) gracefully
            buffer = ".exit";
        }
    }
}
