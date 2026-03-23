#include "vm.h"
#include <iostream>
#include <cstring>

VM::VM(Table& table) : table(table) {}

ExecuteResult VM::execute(const Statement& statement) {
    switch (statement.type) {
        case StatementType::INSERT:
            return execute_insert(statement);
        case StatementType::SELECT:
            return execute_select(statement);
        default:
            return ExecuteResult::UNKNOWN_ERROR;
    }
}

ExecuteResult VM::execute_insert(const Statement& statement) {
    if (statement.args.size() < 3) {
        return ExecuteResult::UNKNOWN_ERROR;
    }

    Row row;
    row.id = std::stoul(statement.args[0]);
    std::strncpy(row.username, statement.args[1].c_str(), COLUMN_USERNAME_SIZE);
    row.username[COLUMN_USERNAME_SIZE] = '\0';
    std::strncpy(row.email, statement.args[2].c_str(), COLUMN_EMAIL_SIZE);
    row.email[COLUMN_EMAIL_SIZE] = '\0';

    table.add_row(row);
    return ExecuteResult::SUCCESS;
}

ExecuteResult VM::execute_select(const Statement& statement) {
    const auto& rows = table.get_rows();
    for (const auto& row : rows) {
        std::cout << "(" << row.id << ", " << row.username << ", " << row.email << ")" << std::endl;
    }
    return ExecuteResult::SUCCESS;
}
