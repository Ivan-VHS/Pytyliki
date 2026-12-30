#include <pytyliki/memory.h>
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>


static void test_zeroize_contract(void) {
    unsigned char secret[32];
    void *near_address_end = (void *)(uintptr_t)(UINTPTR_MAX - 3u);
    size_t index;

    memset(secret, 0xA5, sizeof(secret));
    assert(pl_memory_zeroize(secret, sizeof(secret)) == PL_STATUS_OK);
    for (index = 0u; index < sizeof(secret); ++index)
        assert(secret[index] == 0u);

    assert(pl_memory_zeroize(NULL, 0u) == PL_STATUS_OK);
    assert(pl_memory_zeroize(NULL, 1u) == PL_STATUS_INVALID_ARGUMENT);
    assert(pl_memory_zeroize(near_address_end, 8u) == PL_STATUS_OVERFLOW);
}

static void test_explicit_copy_contracts(void) {
    const unsigned char source[] = {10u, 20u, 30u, 40u};
    const unsigned char expected_forward[] = {0u, 1u, 0u, 1u, 2u, 3u, 4u, 5u};
    const unsigned char expected_backward[] = {2u, 3u, 4u, 5u, 6u, 7u, 6u, 7u};
    unsigned char destination[4] = {0u, 0u, 0u, 0u};
    unsigned char forward[8] = {0u, 1u, 2u, 3u, 4u, 5u, 6u, 7u};
    unsigned char backward[8] = {0u, 1u, 2u, 3u, 4u, 5u, 6u, 7u};
    unsigned char before[8];
    void *near_address_end = (void *)(uintptr_t)(UINTPTR_MAX - 3u);

    /* Empty operations are defined no-ops, including NULL/NULL. */
    assert(pl_memory_copy_nonoverlapping(NULL, NULL, 0u) == PL_STATUS_OK);
    assert(pl_memory_move_overlapping(NULL, NULL, 0u) == PL_STATUS_OK);

    /* Adjacent, non-overlapping buffers are valid. */
    assert(pl_memory_copy_nonoverlapping(destination, source,
                                         sizeof(source)) == PL_STATUS_OK);
    assert(memcmp(destination, source, sizeof(source)) == 0);

    /* Rejected overlap must leave the destination bytes untouched. */
    memcpy(before, forward, sizeof(forward));
    assert(pl_memory_copy_nonoverlapping(forward + 1u, forward,
                                         4u) == PL_STATUS_OVERLAPPING_RANGES);
    assert(memcmp(forward, before, sizeof(forward)) == 0);
    assert(pl_memory_copy_nonoverlapping(forward, forward,
                                         sizeof(forward)) ==
           PL_STATUS_OVERLAPPING_RANGES);
    assert(memcmp(forward, before, sizeof(forward)) == 0);

    /* Explicit move has memmove semantics in both overlap directions. */
    assert(pl_memory_move_overlapping(forward + 2u, forward, 6u) ==
           PL_STATUS_OK);
    assert(memcmp(forward, expected_forward, sizeof(forward)) == 0);
    assert(pl_memory_move_overlapping(backward, backward + 2u, 6u) ==
           PL_STATUS_OK);
    assert(memcmp(backward, expected_backward, sizeof(backward)) == 0);

    /* Non-empty operations reject missing pointers before touching memory. */
    memset(destination, 0xA5, sizeof(destination));
    assert(pl_memory_copy_nonoverlapping(destination, NULL, 1u) ==
           PL_STATUS_INVALID_ARGUMENT);
    assert(destination[0] == 0xA5u && destination[3] == 0xA5u);
    assert(pl_memory_move_overlapping(NULL, source, 1u) ==
           PL_STATUS_INVALID_ARGUMENT);

    /* Address wrap is detected before memcpy/memmove can be reached. */
    assert(pl_memory_copy_nonoverlapping(near_address_end, source,
                                         sizeof(source)) == PL_STATUS_OVERFLOW);
    assert(pl_memory_move_overlapping(destination, near_address_end,
                                      sizeof(source)) == PL_STATUS_OVERFLOW);

    assert(strcmp(pl_status_string(PL_STATUS_OVERLAPPING_RANGES),
                  "overlapping memory ranges") == 0);
}

int main(void){
 double values[]={1,2,3,4,5},value=0;pl_view_t view,slice,ro;
 test_explicit_copy_contracts();
 test_zeroize_contract();
 assert(pl_view_init(&view,values,5,PL_TYPE_F64,sizeof(double),sizeof(values),0)==PL_STATUS_OK);
 assert(pl_view_slice(&view,1,3,&slice)==PL_STATUS_OK);
 assert(pl_view_read_f64(&slice,2,&value)==PL_STATUS_OK&&value==4);
 assert(pl_view_write_f64(&slice,0,9)==PL_STATUS_OK&&values[1]==9);
 assert(pl_view_init(&ro,values,5,PL_TYPE_F64,sizeof(double),sizeof(values),PL_VIEW_READ_ONLY)==PL_STATUS_OK);
 assert(pl_view_write_f64(&ro,0,0)==PL_STATUS_READ_ONLY);
 assert(pl_view_read_f64(&view,5,&value)==PL_STATUS_OUT_OF_RANGE);
 assert(pl_view_init(&view,values,5,PL_TYPE_F64,0,sizeof(values),0)==PL_STATUS_INVALID_ARGUMENT);
 assert(pl_view_init(&view,values,5,PL_TYPE_F64,sizeof(double),sizeof(double),0)==PL_STATUS_OUT_OF_RANGE);
 assert(pl_view_init(&view,NULL,1,PL_TYPE_F64,sizeof(double),sizeof(double),0)==PL_STATUS_INVALID_ARGUMENT);
 pl_view_t address_overflow;
 void *near_address_end=(void *)(uintptr_t)(UINTPTR_MAX-3u);
 assert(pl_view_init(&address_overflow,near_address_end,1u,PL_TYPE_F64,
                     sizeof(double),sizeof(double),0u)==PL_STATUS_OVERFLOW);
 assert(pl_view_init(&address_overflow,values,SIZE_MAX,PL_TYPE_F64,
                     SIZE_MAX,sizeof(values),0u)==PL_STATUS_OVERFLOW);

 unsigned char scratch[160];pl_arena_t arena;
 assert(pl_arena_init(&arena,scratch+1,sizeof(scratch)-1)==PL_STATUS_OK);
 void *a=pl_arena_alloc(&arena,13,8),*b=pl_arena_alloc(&arena,16,16);
 assert(a!=NULL&&b!=NULL&&pl_memory_is_aligned(a,8)&&pl_memory_is_aligned(b,16));
 pl_arena_mark_t mark;assert(pl_arena_mark(&arena,&mark)==PL_STATUS_OK);
 void *c=pl_arena_alloc(&arena,24,32);assert(c!=NULL&&pl_memory_is_aligned(c,32));
 pl_arena_stats_t stats;assert(pl_arena_get_stats(&arena,&stats)==PL_STATUS_OK);
 assert(stats.capacity==sizeof(scratch)-1&&stats.used>mark.used);
 assert(stats.peak_used==stats.used&&stats.allocation_count==3);
 assert(pl_arena_rewind(&arena,mark,1)==PL_STATUS_OK);
 assert(arena.used==mark.used&&arena.allocation_count==mark.allocation_count);
 assert(((unsigned char *)c)[0]==0);
 pl_arena_mark_t invalid_mark={SIZE_MAX,0};
 assert(pl_arena_rewind(&arena,invalid_mark,0)==PL_STATUS_OUT_OF_RANGE);
 assert(pl_arena_alloc(&arena,256,8)==NULL);
 pl_arena_reset(&arena);
 assert(arena.used==0&&arena.allocation_count==0);
 assert(pl_arena_get_stats(&arena,&stats)==PL_STATUS_OK&&stats.peak_used>0);
 pl_arena_destroy(&arena);

 pl_arena_t owned;assert(pl_arena_create(&owned,256,NULL)==PL_STATUS_OK);
 assert(pl_arena_alloc(&owned,32,16)!=NULL);pl_arena_destroy(&owned);assert(owned.memory==NULL);
 /* Pool payload and bitmap metadata must never alias. */
 unsigned char overlapping[64];pl_pool_t rejected_pool;
 assert(pl_pool_init(&rejected_pool,overlapping,32u,overlapping+16u,16u,8u,1u)
        ==PL_STATUS_INVALID_ARGUMENT);
 unsigned char bitmap[4];pl_pool_t pool;
 unsigned char *pool_storage=(unsigned char *)pl_aligned_alloc(16u,256u);
 assert(pool_storage!=NULL);
 assert(pl_pool_init(&pool,pool_storage,256u,bitmap,sizeof(bitmap),24u,16u)==PL_STATUS_OK);
 void *p1=pl_pool_alloc(&pool),*p2=pl_pool_alloc(&pool);
 assert(p1!=NULL&&p2!=NULL&&p1!=p2&&pool.in_use==2);
 /* Corrupted counters must not wrap or release a live bitmap entry. */
 pool.in_use=0u;
 assert(pl_pool_free(&pool,p1)==PL_STATUS_INVALID_ARGUMENT&&pool.in_use==0u);
 pool.in_use=2u;
 pool.in_use=pool.block_count;
 assert(pl_pool_alloc(&pool)==NULL&&pool.in_use==pool.block_count);
 pool.in_use=2u;
 assert(pl_pool_free(&pool,p1)==PL_STATUS_OK&&pool.in_use==1);
 assert(pl_pool_free(&pool,p1)==PL_STATUS_INVALID_ARGUMENT);
 assert(pl_pool_free(&pool,(unsigned char *)p2+1)==PL_STATUS_OUT_OF_RANGE);
 assert(pl_pool_free(&pool,p2)==PL_STATUS_OK&&pool.in_use==0);
 pl_aligned_free(pool_storage);
 pl_chunk_t chunk;assert(pl_view_init(&view,values,5,PL_TYPE_F64,sizeof(double),sizeof(values),0)==PL_STATUS_OK);
 assert(pl_chunk_init(&chunk,&view,4096,7)==PL_STATUS_OK&&chunk.source_offset==4096&&chunk.sequence==7);
 void *aligned=pl_aligned_alloc(64,100);assert(aligned!=NULL&&pl_memory_is_aligned(aligned,64));pl_aligned_free(aligned);
 return 0;
}
