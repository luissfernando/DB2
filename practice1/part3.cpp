#include <vector>
#include <cstdint>
#include <cstring> // memcpy, memset
#include <stdexcept>

using page_id_t = uint32_t;
const page_id_t INVALID_PAGE_ID = 0;

class Page {
    private:
        std::vector<uint8_t> data; // 4096 bytes
        page_id_t pageId;
    public:
        Page(page_id_t id = INVALID_PAGE_ID);
        void writeData(const void* src, size_t offset, size_t len);
        void readData(void* dest, size_t offset, size_t len) const;
        uint32_t getPageId() const;
        void reset();
        // limpiar la página
};