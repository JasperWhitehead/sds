#include <stdlib.h>
#include <dynamic_array.h>
#include <stdio.h>

int sds_da_create(void *create, size_t type_size, sds_da_index_t initial_capacity)
{
    struct sds_da_header *header = malloc(sizeof(struct sds_da_header) + (type_size * initial_capacity));
    if (header == NULL)
    {
        return 1;
    }
    header->capacity = initial_capacity;
    header->size = 0;
    (*(void **)create) = (void *)(header + 1);
    return 0;
}
int sds_da_add(void *ptr_to_data_ptr, size_t amount, size_t type_size)
{
    struct sds_da_header *header = sds_da_get_header(*(void **)ptr_to_data_ptr);
    header->size += amount;
    if (header->size > header->capacity)
    {
        header->capacity = sds_da_get_new_capacity(header);
        
        if (sds_da_reallocate(ptr_to_data_ptr, type_size, header->capacity))
        {
            return 1;
        }
    }
    return 0;
}
int sds_da_sync_add(void *ptr_to_data_ptr, size_t amount, struct sds_da_header *header, size_t type_size)
{
    if ((header->size + amount) > header->capacity)
    {
        if (sds_da_sync_reallocate(ptr_to_data_ptr, type_size, sds_da_get_new_capacity(header)))
        {
            return 1;
        }
    }
    return 0;
}