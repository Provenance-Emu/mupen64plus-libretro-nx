#include <assert.h>
#include "../mupen64plus-core/src/device/rcp/ai/ai_dma_range.h"

int main(void)
{
    size_t offset;
    const size_t ram = 8 * 1024 * 1024;
    assert(ai_dma_range(3, 64, 64, 32, ram, &offset) && offset == 0);
    assert(ai_dma_range(ram - 64, 64, 32, 0, ram, &offset) && offset == ram - 32);
    assert(!ai_dma_range(ram - 32, 64, 64, 0, ram, &offset));
    assert(!ai_dma_range(UINT32_MAX, 64, 64, 0, ram, &offset));
    assert(!ai_dma_range(0, 32, 64, 0, ram, &offset));
    assert(!ai_dma_range(0, 64, 32, 40, ram, &offset));
    assert(!ai_dma_range(0, 64, 32, 32, ram, &offset));
    assert(!ai_dma_range(0, 62, 62, 0, ram, &offset));
    assert(!ai_dma_range(4, UINT32_MAX - 3, 4, 0, ram, &offset));
    return 0;
}
