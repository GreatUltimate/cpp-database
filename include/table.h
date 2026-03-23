#ifndef TABLE_H
#define TABLE_H

#include <vector>
#include <string>
#include "pager.h"

const uint32_t COLUMN_USERNAME_SIZE = 32;
const uint32_t COLUMN_EMAIL_SIZE = 255;

struct Row {
    uint32_t id;
    char username[COLUMN_USERNAME_SIZE + 1];
    char email[COLUMN_EMAIL_SIZE + 1];

    void serialize(void* destination) const;
    void deserialize(const void* source);
};

const uint32_t ID_SIZE = sizeof(uint32_t);
const uint32_t USERNAME_SIZE = COLUMN_USERNAME_SIZE + 1;
const uint32_t EMAIL_SIZE = COLUMN_EMAIL_SIZE + 1;
const uint32_t ROW_SIZE = ID_SIZE + USERNAME_SIZE + EMAIL_SIZE;

class Table {
public:
    explicit Table(const std::string& filename);
    ~Table();

    void add_row(const Row& row);
    std::vector<Row> get_rows();

private:
    Pager pager;
    uint32_t root_page_num;

    void* cursor_value(uint32_t row_num);
};

#endif // TABLE_H
