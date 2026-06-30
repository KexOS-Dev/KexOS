// kernel/mm/pmm.c
#include "pmm.h"
#include "../lib/multiboot.h"
#include "../lib/vga.h"
#include "../lib/stddef.h"
#include "../lib/stdint.h"
#include "../i386/isr.h"

static uint8_t* memory_bitmap = NULL;
static uint32_t total_blocks = 0;
static uint32_t free_blocks = 0;
static uint32_t used_blocks = 0;
static uint32_t memory_start_addr = 0;
static uint32_t memory_end_addr = 0;
static uint32_t bitmap_size = 0;

static inline void set_bit(uint32_t index) {
    memory_bitmap[index / 8] |= (1 << (index % 8));
}

static inline void clear_bit(uint32_t index) {
    memory_bitmap[index / 8] &= ~(1 << (index % 8));
}

static inline uint8_t test_bit(uint32_t index) {
    return (memory_bitmap[index / 8] & (1 << (index % 8))) != 0;
}

static uint32_t find_free_block(void) {
    for (uint32_t i = 0; i < total_blocks; i++) {
        if (!test_bit(i)) {
            return i;
        }
    }
    return (uint32_t)-1;
}

static uint32_t find_free_blocks(size_t count) {
    uint32_t found = 0;
    uint32_t start = 0;
    
    for (uint32_t i = 0; i < total_blocks; i++) {
        if (!test_bit(i)) {
            if (found == 0) {
                start = i;
            }
            found++;
            if (found == count) {
                return start;
            }
        } else {
            found = 0;
        }
    }
    return (uint32_t)-1;
}

void pmm_init(uint32_t memory_start, uint32_t memory_end) {
    memory_start_addr = memory_start;
    memory_end_addr = memory_end;
    
    uint32_t memory_size = memory_end - memory_start;
    total_blocks = memory_size / PMM_BLOCK_SIZE;
    bitmap_size = (total_blocks + PMM_BLOCKS_PER_BYTE - 1) / PMM_BLOCKS_PER_BYTE;
    
    memory_bitmap = (uint8_t*)memory_start;
    
    for (uint32_t i = 0; i < bitmap_size; i++) {
        memory_bitmap[i] = 0;
    }
    
    uint32_t bitmap_blocks = (bitmap_size + PMM_BLOCK_SIZE - 1) / PMM_BLOCK_SIZE;
    uint32_t bitmap_start_block = 0;
    uint32_t bitmap_end_block = bitmap_blocks;
    
    for (uint32_t i = bitmap_start_block; i < bitmap_end_block; i++) {
        set_bit(i);
    }
    
    free_blocks = total_blocks - bitmap_blocks;
    used_blocks = bitmap_blocks;
}

void pmm_init_from_multiboot(struct multiboot_info_t* mboot_info) {
    if (!(mboot_info->flags & (1 << 6))) {
        vga_puts("No memory map available from multiboot\n");
        return;
    }
    
    uint32_t memory_start = 0x100000;
    uint32_t memory_end = 0x1000000;
    
    struct multiboot_memory_map_t* mmap = (struct multiboot_memory_map_t*)mboot_info->mmap_addr;
    uint32_t mmap_end = mboot_info->mmap_addr + mboot_info->mmap_length;
    
    uint32_t max_addr = 0;
    uint32_t min_addr = 0xFFFFFFFF;
    
    while ((uint32_t)mmap < mmap_end) {
        if (mmap->type == MULTIBOOT_MEMORY_AVAILABLE) {
            uint32_t start = mmap->addr_low;
            uint32_t end = start + mmap->len_low;
            
            if (start < min_addr) min_addr = start;
            if (end > max_addr) max_addr = end;
        }
        mmap = (struct multiboot_memory_map_t*)((uint32_t)mmap + mmap->size + 4);
    }
    
    if (max_addr > 0) {
        memory_start = min_addr;
        memory_end = max_addr;
    }
    
    pmm_init(memory_start, memory_end);
}

void* pmm_alloc_block(void) {
    if (free_blocks == 0) {
        return NULL;
    }
    
    uint32_t block_index = find_free_block();
    if (block_index == (uint32_t)-1) {
        return NULL;
    }
    
    set_bit(block_index);
    free_blocks--;
    used_blocks++;
    
    return (void*)(memory_start_addr + (block_index * PMM_BLOCK_SIZE));
}

void* pmm_alloc_blocks(size_t count) {
    if (count == 0 || free_blocks < count) {
        return NULL;
    }
    
    uint32_t start_block = find_free_blocks(count);
    if (start_block == (uint32_t)-1) {
        return NULL;
    }
    
    for (uint32_t i = 0; i < count; i++) {
        set_bit(start_block + i);
    }
    
    free_blocks -= count;
    used_blocks += count;
    
    return (void*)(memory_start_addr + (start_block * PMM_BLOCK_SIZE));
}

void pmm_free_block(void* ptr) {
    if (ptr == NULL) {
        return;
    }
    
    uint32_t addr = (uint32_t)ptr;
    if (addr < memory_start_addr || addr >= memory_end_addr) {
        return;
    }
    
    uint32_t block_index = (addr - memory_start_addr) / PMM_BLOCK_SIZE;
    
    if (!test_bit(block_index)) {
        return;
    }
    
    clear_bit(block_index);
    free_blocks++;
    used_blocks--;
}

void pmm_free_blocks(void* ptr, size_t count) {
    if (ptr == NULL || count == 0) {
        return;
    }
    
    uint32_t addr = (uint32_t)ptr;
    if (addr < memory_start_addr || addr >= memory_end_addr) {
        return;
    }
    
    uint32_t start_block = (addr - memory_start_addr) / PMM_BLOCK_SIZE;
    
    for (uint32_t i = 0; i < count; i++) {
        uint32_t block_index = start_block + i;
        if (block_index >= total_blocks) {
            break;
        }
        if (test_bit(block_index)) {
            clear_bit(block_index);
            free_blocks++;
            used_blocks--;
        }
    }
}

uint32_t pmm_get_free_block_count(void) {
    return free_blocks;
}

uint32_t pmm_get_used_block_count(void) {
    return used_blocks;
}

uint32_t pmm_get_total_block_count(void) {
    return total_blocks;
}

void pmm_print_info(void) {
    vga_puts("Physical Memory Manager\n");
    vga_puts("Memory start: 0x");
    char hex[9];
    for (int i = 7; i >= 0; i--) {
        uint8_t nibble = (memory_start_addr >> (i * 4)) & 0xF;
        hex[7 - i] = (nibble < 10) ? ('0' + nibble) : ('A' + nibble - 10);
    }
    hex[8] = '\0';
    vga_puts(hex);
    vga_puts("\n");
    
    vga_puts("Memory end: 0x");
    for (int i = 7; i >= 0; i--) {
        uint8_t nibble = (memory_end_addr >> (i * 4)) & 0xF;
        hex[7 - i] = (nibble < 10) ? ('0' + nibble) : ('A' + nibble - 10);
    }
    hex[8] = '\0';
    vga_puts(hex);
    vga_puts("\n");
    
    vga_puts("Total blocks: ");
    char num[12];
    int len = 0;
    uint32_t n = total_blocks;
    if (n == 0) {
        num[len++] = '0';
    } else {
        while (n > 0) {
            num[len++] = '0' + (n % 10);
            n /= 10;
        }
        for (int i = 0; i < len / 2; i++) {
            char tmp = num[i];
            num[i] = num[len - 1 - i];
            num[len - 1 - i] = tmp;
        }
    }
    num[len] = '\0';
    vga_puts(num);
    vga_puts("\n");
    
    vga_puts("Free blocks: ");
    n = free_blocks;
    len = 0;
    if (n == 0) {
        num[len++] = '0';
    } else {
        while (n > 0) {
            num[len++] = '0' + (n % 10);
            n /= 10;
        }
        for (int i = 0; i < len / 2; i++) {
            char tmp = num[i];
            num[i] = num[len - 1 - i];
            num[len - 1 - i] = tmp;
        }
    }
    num[len] = '\0';
    vga_puts(num);
    vga_puts("\n");
    
    vga_puts("Used blocks: ");
    n = used_blocks;
    len = 0;
    if (n == 0) {
        num[len++] = '0';
    } else {
        while (n > 0) {
            num[len++] = '0' + (n % 10);
            n /= 10;
        }
        for (int i = 0; i < len / 2; i++) {
            char tmp = num[i];
            num[i] = num[len - 1 - i];
            num[len - 1 - i] = tmp;
        }
    }
    num[len] = '\0';
    vga_puts(num);
    vga_puts("\n");
}
