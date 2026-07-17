// Physical memory allocator, intended to allocate
// memory for user processes, kernel stacks, page table pages,
// and pipe buffers. Allocates 4096-byte pages.

#include "types.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "spinlock.h"

// Contadores globales
int total_allocaciones = 0;
int total_liberaciones = 0;
int paginas_en_uso = 0;
int pico_paginas = 0;

void freerange(void *vstart, void *vend);
extern char end[]; // first address after kernel loaded from ELF file
                   // defined by the kernel linker script in kernel.ld

struct run {
  struct run *next;
};

/* Modificando de LIFO a FIFO*/
struct {
  struct spinlock lock;
  int use_lock;
  struct run *freelist;
  struct run *tail;
} kmem;

// Initialization happens in two phases.
// 1. main() calls kinit1() while still using entrypgdir to place just
// the pages mapped by entrypgdir on free list.
// 2. main() calls kinit2() with the rest of the physical pages
// after installing a full page table that maps them on all cores.
void
kinit1(void *vstart, void *vend)
{
  initlock(&kmem.lock, "kmem");
  kmem.use_lock = 0;
  freerange(vstart, vend);
}

void
kinit2(void *vstart, void *vend)
{
  freerange(vstart, vend);
  kmem.use_lock = 1;
}

void
freerange(void *vstart, void *vend)
{
  char *p;
  p = (char*)PGROUNDUP((uint)vstart);
  for(; p + PGSIZE <= (char*)vend; p += PGSIZE)
    kfree(p);
}
//PAGEBREAK: 21
// Free the page of physical memory pointed at by v,
// which normally should have been returned by a
// call to kalloc().  (The exception is when
// initializing the allocator; see kinit above.)
void
kfree(char *v)
{
  struct run *r;

  if((uint)v % PGSIZE || v < end || V2P(v) >= PHYSTOP)
    panic("kfree");

  // Fill with junk to catch dangling refs.
  memset(v, 1, PGSIZE);

  if(kmem.use_lock)
    acquire(&kmem.lock);
  /*De esta nueva fomra la pagina se guarda al final*/
  r = (struct run*)v;
  r->next = 0;

  if(kmem.freelist == 0){
      kmem.freelist = r;
      kmem.tail = r;
  }else{
      kmem.tail->next = r;
      kmem.tail = r;
  }
  
  total_liberaciones++;

  if(paginas_en_uso > 0)
    paginas_en_uso--;
  if(kmem.use_lock)
    release(&kmem.lock);
}

// Allocate one 4096-byte page of physical memory.
// Returns a pointer that the kernel can use.
// Returns 0 if the memory cannot be allocated.
char*
kalloc(void)
{
  struct run *r;

  if(kmem.use_lock)
    acquire(&kmem.lock);
  /*Por si la cola queda vacia, se limpia el puntero final*/
  r = kmem.freelist;

  if(r){
    //metricas
    total_allocaciones++;
    paginas_en_uso++;

    if(paginas_en_uso > pico_paginas)
        pico_paginas = paginas_en_uso;


    kmem.freelist = r->next;
      
    if(kmem.freelist == 0)
        kmem.tail = 0;
  }
  
  if(kmem.use_lock)
    release(&kmem.lock);
  return (char*)r;
}
void
getmemstats(struct memstats *m)
{
    if(kmem.use_lock) acquire(&kmem.lock);
    m->allocaciones = total_allocaciones;
    m->liberaciones = total_liberaciones;
    m->paginas_uso = paginas_en_uso;
    m->pico_paginas = pico_paginas;
    if(kmem.use_lock) release(&kmem.lock);
}