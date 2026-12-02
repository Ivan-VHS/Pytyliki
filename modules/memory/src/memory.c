#include <pytyliki/memory.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int is_power_of_two(size_t value) {
    return value != 0u && (value & (value - 1u)) == 0u;
}

static int arena_is_valid(const pl_arena *arena) {
    return arena != NULL && arena->storage != NULL &&
           arena->capacity != 0u && arena->used <= arena->capacity;
}

int pl_arena_init(pl_arena *arena, size_t capacity) {
    if (arena == NULL || capacity == 0u) return -1;
    memset(arena, 0, sizeof(*arena));
    arena->storage = (unsigned char *)malloc(capacity);
    if (arena->storage == NULL) return -1;
    arena->capacity = capacity;
    arena->owns_storage = 1;
    return 0;
}

int pl_arena_init_buffer(pl_arena *arena, void *buffer, size_t capacity) {
    if (arena == NULL || buffer == NULL || capacity == 0u) return -1;
    memset(arena, 0, sizeof(*arena));
    arena->storage = (unsigned char *)buffer;
    arena->capacity = capacity;
    arena->owns_storage = 0;
    return 0;
}
pl_status_t pl_view_init(pl_view_t *out,void *data,size_t count,pl_data_type_t type,
                         size_t stride,size_t extent,uint32_t flags){
 size_t elem=pl_data_type_size(type),offset,required;
 if(out==NULL||elem==0u||stride==0u||stride<elem||
    (flags&~(PL_VIEW_READ_ONLY|PL_VIEW_OWNS_DATA))!=0u)return PL_STATUS_INVALID_ARGUMENT;
 if(count!=0u&&data==NULL)return PL_STATUS_INVALID_ARGUMENT;
 if(count==0u){if(extent!=0u)return PL_STATUS_INVALID_ARGUMENT;}
 else{
  if(mul_overflow_size(count-1u,stride,&offset)||add_overflow_size(offset,elem,&required))return PL_STATUS_OVERFLOW;
  if(required>extent)return PL_STATUS_OUT_OF_RANGE;
  /* Validate the numeric address range before constructing any view pointer. */
  if(required>(size_t)(UINTPTR_MAX-(uintptr_t)data))return PL_STATUS_OVERFLOW;
 }
 out->data=data;out->count=count;out->elem_size=elem;out->stride_bytes=stride;
 out->extent_bytes=extent;out->type=type;out->flags=flags;return PL_STATUS_OK;
}

void *pl_arena_calloc(pl_arena *arena, size_t count, size_t element_size, size_t alignment) {
    size_t total;
    void *memory;
    if (count == 0u || element_size == 0u || count > SIZE_MAX / element_size)
        return NULL;
    total = count * element_size;
    memory = pl_arena_alloc(arena, total, alignment);
    if (memory != NULL) memset(memory, 0, total);
    return memory;
}

size_t pl_arena_mark(const pl_arena *arena) {
    return arena_is_valid(arena) ? arena->used : SIZE_MAX;
}

int pl_arena_rewind(pl_arena *arena, size_t mark, int clear_released) {
    if (!arena_is_valid(arena) || mark > arena->used) return -1;
    if (clear_released && mark < arena->used)
        memset(arena->storage + mark, 0, arena->used - mark);
    arena->used = mark;
    arena->allocation_count = 0u;
    return 0;
}

int pl_arena_reset(pl_arena *arena, int clear_memory) {
    if (!arena_is_valid(arena)) return -1;
    if (clear_memory && arena->used != 0u)
        memset(arena->storage, 0, arena->used);
    arena->used = 0u;
    arena->allocation_count = 0u;
    return 0;
}

int pl_arena_get_stats(const pl_arena *arena, pl_arena_stats *out) {
    if (!arena_is_valid(arena) || out == NULL) return -1;
    out->capacity = arena->capacity;
    out->used = arena->used;
    out->available = arena->capacity - arena->used;
    out->peak_used = arena->peak_used;
    out->allocation_count = arena->allocation_count;
    return 0;
}
pl_status_t pl_arena_init(pl_arena_t *a,void *storage,size_t capacity){
 if(a==NULL||(capacity!=0u&&storage==NULL))return PL_STATUS_INVALID_ARGUMENT;
 memset(a,0,sizeof(*a));a->memory=(unsigned char *)storage;a->capacity=capacity;return PL_STATUS_OK;
}
pl_status_t pl_arena_create(pl_arena_t *a,size_t capacity,const pl_allocator_t *allocator){
 pl_allocator_t chosen;void *memory;if(a==NULL||capacity==0u)return PL_STATUS_INVALID_ARGUMENT;
 if(allocator!=NULL){if(allocator->allocate==NULL||allocator->deallocate==NULL)return PL_STATUS_INVALID_ARGUMENT;chosen=*allocator;}
 else{chosen.user_data=NULL;chosen.allocate=default_allocate;chosen.deallocate=default_deallocate;}
 memory=chosen.allocate(chosen.user_data,capacity);if(memory==NULL)return PL_STATUS_OUT_OF_MEMORY;
 memset(a,0,sizeof(*a));a->memory=(unsigned char *)memory;a->capacity=capacity;a->allocator=chosen;a->owns_memory=1u;
 return PL_STATUS_OK;
}
void *pl_arena_alloc(pl_arena_t *a,size_t size,size_t alignment){
 uintptr_t base,current,mask;size_t padding,remaining,aligned,end;
 if(a==NULL||a->memory==NULL||size==0u||!power_of_two(alignment)||a->used>a->capacity)return NULL;
 if(alignment-1u>(size_t)UINTPTR_MAX)return NULL;
 base=(uintptr_t)a->memory;
 if(a->used>(size_t)(UINTPTR_MAX-base))return NULL;
 current=base+(uintptr_t)a->used;mask=(uintptr_t)(alignment-1u);
 padding=(size_t)(((uintptr_t)0u-current)&mask);
 remaining=a->capacity-a->used;
 if(padding>remaining)return NULL;
 if(size>remaining-padding)return NULL;
 aligned=a->used+padding;end=aligned+size;
 a->used=end;
 if(a->used>a->peak_used)a->peak_used=a->used;
 if(a->allocation_count<SIZE_MAX)++a->allocation_count;
 return a->memory+aligned;
}
pl_status_t pl_arena_mark(const pl_arena_t *a,pl_arena_mark_t *out){
 if(a==NULL||out==NULL||a->used>a->capacity||(a->capacity!=0u&&a->memory==NULL))return PL_STATUS_INVALID_ARGUMENT;
 out->used=a->used;out->allocation_count=a->allocation_count;return PL_STATUS_OK;
}
pl_status_t pl_arena_rewind(pl_arena_t *a,pl_arena_mark_t mark,int clear_released){
 if(a==NULL||a->used>a->capacity||(a->capacity!=0u&&a->memory==NULL))return PL_STATUS_INVALID_ARGUMENT;
 if(mark.used>a->used||mark.allocation_count>a->allocation_count)return PL_STATUS_OUT_OF_RANGE;
 if(clear_released&&mark.used<a->used)memset(a->memory+mark.used,0,a->used-mark.used);
 a->used=mark.used;a->allocation_count=mark.allocation_count;return PL_STATUS_OK;
}
pl_status_t pl_arena_get_stats(const pl_arena_t *a,pl_arena_stats_t *out){
 if(a==NULL||out==NULL||a->used>a->capacity||(a->capacity!=0u&&a->memory==NULL))return PL_STATUS_INVALID_ARGUMENT;
 out->capacity=a->capacity;out->used=a->used;out->available=a->capacity-a->used;
 out->peak_used=a->peak_used;out->allocation_count=a->allocation_count;return PL_STATUS_OK;
}
void pl_arena_reset(pl_arena_t *a){if(a!=NULL){a->used=0u;a->allocation_count=0u;}}
void pl_arena_destroy(pl_arena_t *a){
 if(a==NULL)return;if(a->owns_memory&&a->allocator.deallocate!=NULL)a->allocator.deallocate(a->allocator.user_data,a->memory);
 memset(a,0,sizeof(*a));
}
pl_status_t pl_pool_init(pl_pool_t *p,void *storage,size_t storage_bytes,void *bitmap,
                         size_t bitmap_bytes,size_t block_size,size_t alignment){
 size_t stride,blocks,need;
 if(p==NULL||storage==NULL||bitmap==NULL||block_size==0u||!power_of_two(alignment)||
    !pl_memory_is_aligned(storage,alignment))return PL_STATUS_INVALID_ARGUMENT;
 if(!align_up_size(block_size,alignment,&stride))return PL_STATUS_OVERFLOW;
 blocks=storage_bytes/stride;if(blocks==0u)return PL_STATUS_OUT_OF_RANGE;
 need=blocks/8u+(blocks%8u!=0u?1u:0u);if(bitmap_bytes<need)return PL_STATUS_OUT_OF_RANGE;
 /*
  * The bitmap is mutable allocator metadata. If it overlaps the pool's data
  * region, initialization or later allocation can silently corrupt payloads.
  * Check integer address ranges before touching either caller-owned region.
  */
 {
  uintptr_t storage_begin=(uintptr_t)storage,bitmap_begin=(uintptr_t)bitmap;
  uintptr_t storage_end,bitmap_end;
  if(storage_bytes>(size_t)(UINTPTR_MAX-storage_begin) ||
     need>(size_t)(UINTPTR_MAX-bitmap_begin))return PL_STATUS_OVERFLOW;
  storage_end=storage_begin+(uintptr_t)storage_bytes;
  bitmap_end=bitmap_begin+(uintptr_t)need;
  if(storage_begin<bitmap_end && bitmap_begin<storage_end)
   return PL_STATUS_INVALID_ARGUMENT;
 }
 memset(p,0,sizeof(*p));memset(bitmap,0,need);p->storage=(unsigned char *)storage;
 p->bitmap=(unsigned char *)bitmap;p->storage_bytes=storage_bytes;p->bitmap_bytes=bitmap_bytes;
 p->block_size=block_size;p->stride_bytes=stride;p->block_count=blocks;return PL_STATUS_OK;
}
void *pl_pool_alloc(pl_pool_t *p){
 if(p==NULL||p->storage==NULL||p->bitmap==NULL)return NULL;
 /* Never let inconsistent public counters wrap or exceed the pool capacity. */
 if(p->in_use>=p->block_count)return NULL;
 bitmap_bytes=p->block_count/8u+(p->block_count%8u!=0u?1u:0u);
 for(size_t byte=0u;byte<bitmap_bytes;byte++){
  unsigned char occupied=p->bitmap[byte];
  size_t first=byte*8u,remaining=p->block_count-first;
  size_t bits=remaining<8u?remaining:8u;
  if(occupied==0xFFu)continue;
  for(size_t bit=0u;bit<bits;bit++){
   unsigned char mask=(unsigned char)(1u<<bit);
   if((occupied&mask)==0u){
    size_t index=first+bit;
    p->bitmap[byte]=(unsigned char)(occupied|mask);
    ++p->in_use;
    return p->storage+index*p->stride_bytes;
   }
  }
 }
 return NULL;
}
pl_status_t pl_pool_free(pl_pool_t *p,void *block){
 uintptr_t base,address,delta;size_t index;unsigned char mask;
 if(p==NULL||block==NULL||p->storage==NULL||p->bitmap==NULL)return PL_STATUS_INVALID_ARGUMENT;
 base=(uintptr_t)p->storage;address=(uintptr_t)block;if(address<base)return PL_STATUS_OUT_OF_RANGE;
 delta=address-base;if(delta>=p->storage_bytes||delta%p->stride_bytes!=0u)return PL_STATUS_OUT_OF_RANGE;
 index=(size_t)(delta/p->stride_bytes);if(index>=p->block_count)return PL_STATUS_OUT_OF_RANGE;
 mask=(unsigned char)(1u<<(index&7u));if((p->bitmap[index>>3u]&mask)==0u)return PL_STATUS_INVALID_ARGUMENT;
 if(p->in_use==0u)return PL_STATUS_INVALID_ARGUMENT;
 p->bitmap[index>>3u]=(unsigned char)(p->bitmap[index>>3u]&(unsigned char)~mask);--p->in_use;return PL_STATUS_OK;
}
