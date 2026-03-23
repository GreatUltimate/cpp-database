#ifndef VM_H
#define VM_H

#include "parser.h"
#include "table.h"

enum class ExecuteResult {
    SUCCESS,
    TABLE_FULL,
    UNKNOWN_ERROR
};

class VM {
public:
    explicit VM(Table& table);
    ExecuteResult execute(const Statement& statement);

private:
    Table& table;

    ExecuteResult execute_insert(const Statement& statement);
    ExecuteResult execute_select(const Statement& statement);
};

#endif // VM_H
