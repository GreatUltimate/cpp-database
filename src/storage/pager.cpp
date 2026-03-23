#include "pager.h"
#include <iostream>
#include <cstring>
#include <unistd.h>

Pager::Pager(const std::string& filename) {
    file.open(filename, std::ios::in | std::ios::out | std::ios::binary);
    if (!file.is_open()) {
        file.open(filename, std::ios::in | std::ios::out | std::ios::binary | std::ios::trunc);
    }

    file.seekg(0, std::ios::end);
    file_length = file.tellg();

    for (uint32_t i = 0; i < TABLE_MAX_PAGES; i++) {
        pages[i] = nullptr;
    }
}

Pager::~Pager() {
    for (uint32_t i = 0; i < TABLE_MAX_PAGES; i++) {
        if (pages[i]) {
            flush(i);
            free(pages[i]);
            pages[i] = nullptr;
        }
    }
    file.close();
}

void* Pager::get_page(uint32_t page_num) {
    if (page_num >= TABLE_MAX_PAGES) {
        std::cerr << "Tried to fetch page number out of bounds: " << page_num << std::endl;
        exit(EXIT_FAILURE);
    }

    if (pages[page_num] == nullptr) {
        // Cache miss. Allocate memory and load from file.
        void* page = malloc(PAGE_SIZE);
        uint32_t num_pages = file_length / PAGE_SIZE;

        // We might save a partial page at the end of the file
        if (file_length % PAGE_SIZE) {
            num_pages += 1;
        }

        if (page_num <= num_pages) {
            file.seekg(page_num * PAGE_SIZE, std::ios::beg);
            file.read((char*)page, PAGE_SIZE);
            if (file.eof()) {
                // Clear the rest of the page if it's EOF
                // (though usually we'd only read what's there)
            }
        }

        pages[page_num] = page;
    }

    return pages[page_num];
}

void Pager::flush(uint32_t page_num) {
    if (pages[page_num] == nullptr) {
        return;
    }

    file.seekp(page_num * PAGE_SIZE, std::ios::beg);
    file.write((char*)pages[page_num], PAGE_SIZE);
    file.flush();
}

uint32_t Pager::get_file_length() const {
    return file_length;
}
