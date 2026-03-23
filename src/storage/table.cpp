#include "table.h"
#include "btree.h"
#include <cstring>

void Row::serialize(void* destination) const {
    char* dest = (char*)destination;
    std::memcpy(dest + 0, &id, ID_SIZE);
    std::memcpy(dest + ID_SIZE, username, USERNAME_SIZE);
    std::memcpy(dest + ID_SIZE + USERNAME_SIZE, email, EMAIL_SIZE);
}

void Row::deserialize(const void* source) {
    const char* src = (const char*)source;
    std::memcpy(&id, src + 0, ID_SIZE);
    std::memcpy(username, src + ID_SIZE, USERNAME_SIZE);
    std::memcpy(email, src + ID_SIZE + USERNAME_SIZE, EMAIL_SIZE);
}

Table::Table(const std::string& filename) : pager(filename), root_page_num(0) {
    if (pager.get_file_length() == 0) {
        // New database file. Initialize page 0 as leaf node.
        void* root_node = pager.get_page(0);
        uint8_t* type = (uint8_t*)root_node + NODE_TYPE_OFFSET;
        *type = (uint8_t)NodeType::LEAF;
        uint8_t* is_root = (uint8_t*)root_node + IS_ROOT_OFFSET;
        *is_root = 1;
        uint32_t* num_cells = (uint32_t*)((char*)root_node + LEAF_NODE_NUM_CELLS_OFFSET);
        *num_cells = 0;
    }
}

Table::~Table() {}

void* Table::cursor_value(uint32_t row_num) {
    uint32_t page_num = row_num / LEAF_NODE_MAX_CELLS;
    void* page = pager.get_page(page_num);
    uint32_t row_offset = row_num % LEAF_NODE_MAX_CELLS;
    uint32_t byte_offset = LEAF_NODE_HEADER_SIZE + row_offset * LEAF_NODE_CELL_SIZE;
    return (char*)page + byte_offset + LEAF_NODE_KEY_SIZE;
}

void Table::add_row(const Row& row) {
    // For now, simple sequential insert into leaf node at page 0
    void* root_node = pager.get_page(root_page_num);
    uint32_t* num_cells = (uint32_t*)((char*)root_node + LEAF_NODE_NUM_CELLS_OFFSET);
    
    if (*num_cells >= LEAF_NODE_MAX_CELLS) {
        // Handle splitting (not implemented in this simplistic version)
        return;
    }

    uint32_t cell_offset = LEAF_NODE_HEADER_SIZE + (*num_cells) * LEAF_NODE_CELL_SIZE;
    void* cell = (char*)root_node + cell_offset;
    
    std::memcpy(cell, &row.id, LEAF_NODE_KEY_SIZE);
    row.serialize((char*)cell + LEAF_NODE_KEY_SIZE);
    
    (*num_cells)++;
}

std::vector<Row> Table::get_rows() {
    std::vector<Row> rows;
    void* root_node = pager.get_page(root_page_num);
    uint32_t* num_cells = (uint32_t*)((char*)root_node + LEAF_NODE_NUM_CELLS_OFFSET);

    for (uint32_t i = 0; i < *num_cells; i++) {
        uint32_t cell_offset = LEAF_NODE_HEADER_SIZE + i * LEAF_NODE_CELL_SIZE;
        void* cell = (char*)root_node + cell_offset;
        Row row;
        row.deserialize((char*)cell + LEAF_NODE_KEY_SIZE);
        rows.push_back(row);
    }
    return rows;
}
