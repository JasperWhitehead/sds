#ifndef SDS_DYNAMIC_ARRAY_H
#define SDS_DYNAMIC_ARRAY_H
#include <stddef.h>
#include <stdlib.h>
#include <math.h>
typedef size_t sds_dynamic_array_index_t;
struct sds_dynamic_array_header{
  sds_dynamic_array_index_t capacity;
  sds_dynamic_array_index_t size;
};
static inline sds_dynamic_array_index_t sds_dynamic_array_get_new_capacity(sds_dynamic_array_index_t capacity, sds_dynamic_array_index_t size){
  return (capacity == 0) ? pow((double)2, (double)ceil(log2((double)size))) : (capacity * pow((double)2, (double)(ceil(log2((double)size / (double)capacity)))));
}
static inline void *sds_dynamic_array_get(void *data, size_t type_size, sds_dynamic_array_index_t index){
  return ((void *)(((unsigned char *)data) + (type_size * index)));
}
static inline struct sds_dynamic_array_header *sds_dynamic_array_get_header(void *data){
  return (((struct sds_dynamic_array_header *)data) - 1);
}
int sds_dynamic_array_create(void *create, size_t type_size, sds_dynamic_array_index_t initial_capacity);
static inline void sds_dynamic_array_free(void *data){
  free(sds_dynamic_array_get_header(data));
}
int sds_dynamic_array_reallocate(void *ptr_to_data_ptr, size_t type_size, sds_dynamic_array_index_t new_capacity);
int sds_dynamic_array_add(void *ptr_to_data_ptr, size_t amount, size_t type_size);
static inline void sds_dynamic_array_pop(void *data){
  sds_dynamic_array_get_header(data)->size--;
}
static inline void sds_dynamic_array_clear(void *data){
  sds_dynamic_array_get_header(data)->size = 0;
}
static inline sds_dynamic_array_index_t sds_dynamic_array_get_size(void *data){
  return sds_dynamic_array_get_header(data)->size;
}
static inline sds_dynamic_array_index_t sds_dynamic_array_get_capacity(void *data){
  return sds_dynamic_array_get_header(data)->capacity;
}
int sds_dynamic_array_sync_create(void *create, size_t type_size, struct sds_dynamic_array_header *header);
static inline void sds_dynamic_array_sync_free(void *data){
  free(data);
}
int sds_dynamic_array_sync_reallocate(void *ptr_to_data_ptr, sds_dynamic_array_index_t new_capacity, size_t type_size);
sds_dynamic_array_index_t sds_dynamic_array_sync_add(struct sds_dynamic_array_header *header, size_t amount);
static inline void sds_dynamic_array_sync_pop(struct sds_dynamic_array_header *header){
  header->size--;
}
static inline void sds_dynamic_array_sync_clear(struct sds_dynamic_array_header *header){
  header->size = 0;
}
#endif