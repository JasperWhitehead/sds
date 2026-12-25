#include <stdlib.h>
#include <sds_dynamic_array.h>
#include <stdio.h>
int sds_dynamic_array_create(void *create, size_t type_size, sds_dynamic_array_index_t initial_capacity){
  struct sds_dynamic_array_header *header = malloc(sizeof(struct sds_dynamic_array_header) + (type_size * initial_capacity));
  if ((header == NULL) && (sizeof(struct sds_dynamic_array_header) * initial_capacity != 0)){
    return 1;
  }
  header->capacity = initial_capacity;
  header->size = 0;
  (*(void **)create) = (void *)(header + 1);
  return 0;
}
int sds_dynamic_array_reallocate(void *ptr_to_data_ptr, size_t type_size, sds_dynamic_array_index_t new_capacity){
  (*(void **)ptr_to_data_ptr) = ((struct sds_dynamic_array_header *)realloc(sds_dynamic_array_get_header(*(void **)ptr_to_data_ptr), sizeof(struct sds_dynamic_array_header) + (type_size * new_capacity)) + 1);
  if ((*(void **)ptr_to_data_ptr) == NULL){
    return 1;
  }
  return 0;
}
int sds_dynamic_array_add(void *ptr_to_data_ptr, size_t amount, size_t type_size){
  struct sds_dynamic_array_header *header = sds_dynamic_array_get_header(*(void **)ptr_to_data_ptr);
  header->size += amount;
  if (header->size > header->capacity){
    header->capacity = sds_dynamic_array_get_new_capacity(header->capacity, header->size);
    if (sds_dynamic_array_reallocate(ptr_to_data_ptr, type_size, header->capacity)){
      return 1;
    }
  }
  return 0;
}
int sds_dynamic_array_sync_create(void *create, size_t type_size, struct sds_dynamic_array_header *header){
  (*(void **)create) = malloc(type_size * header->capacity);
  if (((*(void **)create) == NULL) && (type_size * header->capacity != 0)){
    return 1;
  }
  return 0;
}
int sds_dynamic_array_sync_reallocate(void *ptr_to_data_ptr, sds_dynamic_array_index_t new_capacity, size_t type_size){
  (*(void **)ptr_to_data_ptr) = realloc((*(void **)ptr_to_data_ptr), (type_size * new_capacity));
  if ((*(void **)ptr_to_data_ptr) == NULL){
    return 1;
  }
  return 0;
}
sds_dynamic_array_index_t sds_dynamic_array_sync_add(struct sds_dynamic_array_header *header, size_t amount){
  header->size += amount;
  header->capacity = (header->size > header->capacity) ? sds_dynamic_array_get_new_capacity(header->capacity, header->size) : header->capacity;
  return header->capacity;
}