#include <iostream>
#include <string>
#include "input_buffer.h"
#include "lexer.h"
#include "parser.h"
#include "table.h"
#include "vm.h"

void print_prompt() {
    std::cout << "db > ";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Must supply a database filename." << std::endl;
        exit(EXIT_FAILURE);
    }

    std::string filename = argv[1];
    Table table(filename);
    VM vm(table);

    InputBuffer input_buffer;

    while (true) {
        print_prompt();
        input_buffer.read_input();

        if (input_buffer.buffer.empty()) {
            continue;
        }

        if (input_buffer.buffer[0] == '.') {
            if (input_buffer.buffer == ".exit") {
                std::cout << "Exiting database engine. Goodbye!" << std::endl;
                break;
            } else {
                std::cout << "Unrecognized command: " << input_buffer.buffer << std::endl;
                continue;
            }
        }

        Lexer lexer(input_buffer.buffer);
        std::vector<Token> tokens = lexer.tokenize();
        
        Parser parser(tokens);
        Statement statement = parser.parse();

        if (statement.type == StatementType::INVALID) {
            std::cout << "Unrecognized keyword at start of '" << input_buffer.buffer << "'." << std::endl;
            continue;
        }

        ExecuteResult result = vm.execute(statement);
        if (result == ExecuteResult::SUCCESS) {
            std::cout << "Executed." << std::endl;
        } else {
            std::cout << "Error executing statement." << std::endl;
        }
    }

    return 0;
}
