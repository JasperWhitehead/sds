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

int sds_da_create(void *create, size_t type_size, sds_da_index_t initial_capacity);
int sds_da_add(void *ptr_to_data_ptr, size_t amount, size_t type_size);

int sds_da_sync_add(void *ptr_to_data_ptr, size_t amount, struct sds_da_header *header, size_t type_size);

static inline sds_da_index_t sds_da_get_new_capacity(struct sds_da_header *header)
{
    return (header->capacity == 0) ? pow((double)2, (double)ceil(log2((double)header->size))) : (header->capacity * pow((double)2, (double)(ceil(log2((double)header->size / (double)header->capacity)))));
}
static inline struct sds_da_header *sds_da_get_header(void *data)
{
    return (((struct sds_da_header *)data) - 1);
}
static inline int sds_da_sync_create(void *create, size_t type_size, sds_da_index_t initial_capacity)
{
    (*(void **)create) = malloc(type_size * initial_capacity);
    if ((*(void **)create) == NULL)
    {
        return 1;
    }
    return 0;
}
static inline int sds_da_reallocate(void *data, size_t type_size, sds_da_index_t new_capacity)
{
    (*(void **)data) = ((struct sds_da_header *)realloc(sds_da_get_header(*(void **)data), sizeof(struct sds_da_header) + (type_size * new_capacity)) + 1);
    if ((*(void **)data) == NULL)
    {
        return 1;
    }
    return 0;
}
static inline int sds_da_sync_reallocate(void *data, size_t type_size, sds_da_index_t new_capacity)
{
    (*(void **)data) = realloc(data, (type_size * new_capacity));
    if ((*(void **)data) == NULL)
    {
        return 1;
    }
    return 0;
}
static inline void sds_da_sync_free(void *data)
{
    free(data);
}
static inline void sds_da_free(void *data)
{
    free(sds_da_get_header(data));
}
static inline void *sds_da_get(void *data, size_t type_size, sds_da_index_t index)
{
    return ((void *)(((unsigned char *)data) + (type_size * index)));
}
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
#endif