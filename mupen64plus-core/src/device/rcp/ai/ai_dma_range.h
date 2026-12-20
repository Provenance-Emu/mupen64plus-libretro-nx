#ifndef M64P_AI_DMA_RANGE_H
#define M64P_AI_DMA_RANGE_H

#include <stdint.h>
#include <stddef.h>

/* AI addresses select words. Each backend sample is a complete stereo pair. */
static inline int ai_dma_range(uint32_t address, uint32_t length, uint32_t last,
        uint32_t remaining, size_t ram_size, size_t* offset)
{
    size_t base = address & ~UINT32_C(3);
    if (remaining >= last || last > length || ((length | last | remaining) & 3) != 0)
        return 0;
    if (base > ram_size || length - remaining > ram_size - base)
        return 0;

    *offset = base + (length - last);
    return 1;
}

#endif
