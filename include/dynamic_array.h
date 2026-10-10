#ifndef SDS_DYNAMIC_ARRAY_H
#define SDS_DYNAMIC_ARRAY_H

#include <stddef.h>
#include <stdlib.h>
#include <math.h>

// dynamic array
typedef size_t sds_da_index_t;

struct sds_da_header
{
  sds_da_index_t capacity;
  sds_da_index_t size;
};

static inline sds_da_index_t sds_da_get_new_capacity(sds_da_index_t capacity, sds_da_index_t size)
{
  return (capacity == 0) ? pow((double)2, (double)ceil(log2((double)size))) : (capacity * pow((double)2, (double)(ceil(log2((double)size / (double)capacity)))));
}
static inline void *sds_da_get(void *data, size_t type_size, sds_da_index_t index)
{
  return ((void *)(((unsigned char *)data) + (type_size * index)));
}

// da
// dynamic array
static inline struct sds_da_header *sds_da_get_header(void *data)
{
  return (((struct sds_da_header *)data) - 1);
}

int sds_da_create(void *create, size_t type_size, sds_da_index_t initial_capacity);
static inline void sds_da_free(void *data)
{
  free(sds_da_get_header(data));
}
int sds_da_reallocate(void *ptr_to_data_ptr, size_t type_size, sds_da_index_t new_capacity);
int sds_da_add(void *ptr_to_data_ptr, size_t amount, size_t type_size);

static inline void sds_da_pop(void *data)
{
  sds_da_get_header(data)->size--;
}
static inline void sds_da_clear(void *data)
{
  sds_da_get_header(data)->size = 0;
}
static inline sds_da_index_t sds_da_get_size(void *data)
{
  return sds_da_get_header(data)->size;
}
static inline sds_da_index_t sds_da_get_capacity(void *data)
{
  return sds_da_get_header(data)->capacity;
}

// da_sync
// dynamic array sync
int sds_da_sync_create(void *create, size_t type_size, struct sds_da_header *header);
static inline void sds_da_sync_free(void *data)
{
  free(data);
}
int sds_da_sync_reallocate(void *ptr_to_data_ptr, sds_da_index_t new_capacity, size_t type_size);
sds_da_index_t sds_da_sync_add(struct sds_da_header *header, size_t amount);
static inline void sds_da_sync_pop(struct sds_da_header *header)
{
  header->size--;
}
static inline void sds_da_sync_clear(struct sds_da_header *header)
{
  header->size = 0;
}
#endif