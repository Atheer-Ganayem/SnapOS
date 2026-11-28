#include <mm.h>
#include <task.h>
#include <paging.h>
#include <uaccess.h>

struct mm_struct* mm_create() {
  struct mm_struct* mm = kzalloc(sizeof(struct mm_struct));
  if (!mm)
    return ERR_PTR(-ENOMEM);

  pgd_t* pgd = vmm_copy_kpgtbl();
  if (IS_ERR(pgd)) {
    kfree(mm);
    return (struct mm_struct*)pgd;
  }

  mm->pgd = pgd;
  mm->allocs_head = NULL;
  mm->ref_count = 1;

  return mm;
}

struct mm_allocation* mm_create_alloc(void* addr, uint64_t page_count, pgprot_t pgprot) {
  struct mm_allocation* alloc = kmalloc(sizeof(struct mm_allocation));
  if (!alloc)
    return ERR_PTR(-ENOMEM);

  alloc->addr = addr;
  alloc->page_count = page_count;
  alloc->pgprot = pgprot;
  alloc->next = NULL;

  return alloc;
}

static void mm_insert_alloc(struct mm_struct* mm, struct mm_allocation* alloc) {
  if (!mm->allocs_head) {
    mm->allocs_head = alloc;
    return;
  }

  if ((uintptr_t)mm->allocs_head->addr >= (uintptr_t)alloc->addr) {
    alloc->next = mm->allocs_head;
    mm->allocs_head = alloc;
    return;
  }

  struct mm_allocation* prev = mm->allocs_head;
  struct mm_allocation* cur = mm->allocs_head->next;
  
  while (cur) {
    if ((uintptr_t)cur->addr >= (uintptr_t)alloc->addr) {
      prev->next = alloc;
      alloc->next = cur;
      return;
    }
    prev = cur;
    cur = cur->next;
  }

  // cur = NULL:
  prev->next = alloc;
}

int mm_add_alloc(struct mm_struct* mm, void* addr, uint64_t page_count, pgprot_t pgprot) {
  struct mm_allocation* alloc = mm_create_alloc(addr, page_count, pgprot);
  if (IS_ERR(alloc))
    return PTR_ERR(alloc);
  
  mm_insert_alloc(mm, alloc);

  return 0;
}

int mm_alloc_main_stack(struct mm_struct* mm) {
  void* bottom = (void*)((uintptr_t)(TASK_USER_STACK_TOP_ADDR - TASK_USER_STACK_SIZE));
  pgprot_t prot = {.prot_flags = PAGE_NO_EXECUTE | PAGE_RW | PAGE_USER, .allow_overwrite = false};

  if (vmm_alloc_range(mm->pgd, bottom, TASK_USER_STACK_SIZE, prot) < 0) {
    return -ENOMEM;
  }

  int res = mm_add_alloc(mm, bottom, TASK_USER_STACK_PAGE_COUNT, prot);
  if (res < 0) {
    // TODO: clean up;
    return res;
  }

  return 0;
}

#include <drivers/vga.h>
void mm_put(struct mm_struct* mm) {
  mm->ref_count--;

  // if (mm->ref_count == 0) {
  //   // struct mm_allocation* cur = mm->allocs_head;
    
  //   // TODO: this was wrong, i was freeing without tracking physical address.
  //   // while (cur) {
  //   //   vga_print("loop\n");
  //   //   vga_putchar('0'+ cur->page_count);
  //   //   vga_print("0\n");
  //   //   free_pages(cur->addr, cur->page_count);
  //   //   vga_print("1\n");
  //   //   struct mm_allocation* next = cur->next;
  //   //   vga_print("2\n");
  //   //   kfree(cur);
  //   //   vga_print("3\n");
  //   //   cur = next;
  //   // }
  // }
}

static int mm_clone_alloc(struct mm_struct* mm, struct mm_allocation* alloc) {
  void* addr = alloc->addr;
  int res = mm_add_alloc(mm, addr, alloc->page_count, alloc->pgprot);
  if (res) {
    return res;
  }

  for (uint64_t i = 0; i < alloc->page_count; i++, addr += PAGE_SIZE) {
    void* frame = alloc_page();
    if (!frame) {
      // TODO: cleanup.
      return -ENOMEM;
    }

    vmm_map_page(mm->pgd, addr, VIRT_TO_PHYS(frame), alloc->pgprot);
    if (copy_from_user(frame, addr, PAGE_SIZE)) {
      // TODO: cleanup.
      return -EFAULT;
    }
  }

  return 0;
}

struct mm_struct* mm_clone(struct mm_struct* mm) {
  struct mm_struct* clone = mm_create();
  if (IS_ERR(clone))
    return clone;

  struct mm_allocation* alloc = mm->allocs_head;
  while (alloc) {
    int res = mm_clone_alloc(clone, alloc);
    if (res) {
      // TODO: cleanup.
      return ERR_PTR(res);
    }
    alloc = alloc->next;
  }

  return clone;
}