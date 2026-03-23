#ifndef PAGER_H
#define PAGER_H

#include <string>
#include <vector>
#include <fstream>

const uint32_t PAGE_SIZE = 4096;
const uint32_t TABLE_MAX_PAGES = 100;

class Pager {
public:
    explicit Pager(const std::string& filename);
    ~Pager();

    void* get_page(uint32_t page_num);
    void flush(uint32_t page_num);
    uint32_t get_file_length() const;

private:
    std::fstream file;
    uint32_t file_length;
    void* pages[TABLE_MAX_PAGES];

    void load_page_from_disk(uint32_t page_num);
};

#endif // PAGER_H
