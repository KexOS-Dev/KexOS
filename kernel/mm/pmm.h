// kernel/mm/pmm.h
#ifndef PMM_H
#define PMM_H

#include <stdint.h>
#include <stddef.h>
#include <lib/multiboot.h>

#define PMM_BLOCK_SIZE 4096
#define PMM_BLOCKS_PER_BYTE 8

void pmm_init(uint32_t memory_start, uint32_t memory_end);
void pmm_init_from_multiboot(struct multiboot_info_t* mboot_info);
void* pmm_alloc_block(void);
void* pmm_alloc_blocks(size_t count);
void pmm_free_block(void* ptr);
void pmm_free_blocks(void* ptr, size_t count);
uint32_t pmm_get_free_block_count(void);
uint32_t pmm_get_used_block_count(void);
uint32_t pmm_get_total_block_count(void);
void pmm_print_info(void);

#endif
