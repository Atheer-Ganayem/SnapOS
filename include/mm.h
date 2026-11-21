#ifndef MM_H
#define MM_H

#include <stdint.h>
#include <stddef.h>
#include <types.h>
#include <asm/setup.h>
#include <asm/paging.h>

extern char _kernel_end;

#define KERNEL_START_PHYS_ADDR  0x1000000ULL // 16MiB
#define KERNEL_START_VIRT_ADDR  0xFFFFFFFF81000000ULL // 16MiB
#define MIN_USABLE_PADDR _MIN_USABLE_PADDR
#define ID_VIRT_REGION_START    0xffff888000000000ULL
#define PHYS_TO_VIRT(x) ((void*)(((uintptr_t)x) + ID_VIRT_REGION_START))
#define VIRT_TO_PHYS(x) ((void*)(((uintptr_t)x) - ID_VIRT_REGION_START))

#define USER_ADDRESS_MAX  0x7FFFFFFFFFFFULL
#define ACCESS_OK(addr, size) likely(((addr + size) >= addr) && ((uintptr_t)(addr + size) < (uintptr_t)USER_ADDRESS_MAX))

typedef void* (*pmm_alloc_frame_func_t)(void);

extern pmm_alloc_frame_func_t pmm_current_alloc_frame;

typedef enum { 
  PHYS_REGION_USABLE = 1, 
  PHYS_REGION_RESERVED,
  PHYS_REGION_ACPI_RECLAIMABLE,
  PHYS_REGION_ACPI_NVS,
  PHYS_REGION_BAD,
  PHYS_REGION_TYPE_COUNT,
} phys_region_type_t;

struct phys_region {
  uint64_t start;
  uint64_t end;
  phys_region_type_t type;
};

struct phys_iovec {
  uint64_t addr;
  uint64_t length;
};

struct mm_allocation {
  void* addr;
  uint64_t page_count;
  pgprot_t pgprot;
  struct mm_allocation* next;
};

struct mm_struct {
  pgd_t* pgd;
  void* user_stack;
  struct mm_allocation* allocs_head;
  uint32_t ref_count;
};

int early_pmm_init();
void* early_pmm_alloc_frame();
void* early_pmm_alloc_continuous_frames(size_t count);
void* early_pmm_get_max_usable();
void* ealry_pmm_get_cursor();
void* pmm_alloc_frame();

int vmm_init();
void* ioremap(uint64_t paddr, uint64_t size);
void vmm_map_page(pgd_t* pgd, void* vaddr, void* paddr, pgprot_t prot);
int vmm_alloc_page(pgd_t* pgd, void* vaddr, pgprot_t prot);
ssize_t vmm_alloc_range(pgd_t* pgd, void* vaddr, size_t size, pgprot_t prot);
pgd_t* vmm_get_kpgd();
pgd_t* vmm_copy_kpgtbl();

int pmm_init();
void* pmm_alloc_frame();
void pmm_free_frame(void* paddr);
void* pmm_alloc_contiguous_frames(size_t count);
void pmm_free_contiguous_frames(void* paddr, size_t count);

void* kmalloc(size_t size);
void* kzalloc(size_t size);
void kfree(void* ptr);
void* alloc_page();
void* alloc_pages(size_t count);
void free_page(void* vaddr);
void free_pages(void* vaddr, size_t count);

struct mm_struct* mm_create();
int mm_add_alloc(struct mm_struct* mm, void* addr, uint64_t page_count, pgprot_t pgprot);
int mm_alloc_main_stack(struct mm_struct* mm);
void mm_put(struct mm_struct* mm);
struct mm_struct* mm_clone(struct mm_struct* mm);

#endif