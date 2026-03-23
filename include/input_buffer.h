#ifndef INPUT_BUFFER_H
#define INPUT_BUFFER_H

#include <string>

class InputBuffer {
public:
    std::string buffer;

    InputBuffer() = default;
    void read_input();
};

#endif // INPUT_BUFFER_H
