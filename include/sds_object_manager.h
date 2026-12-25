#ifndef SDS_OBJECT_MANAGER_H
#define SDS_OBJECT_MANAGER_H
#include <stddef.h>
#include <sds_macros.h>
#include <sds_dynamic_array.h>
struct sds_space_managed_dynamic_array
{
  sds_dynamic_array_index_t *queue_arr;
  void *data_arr;
};
int sds_space_managed_dynamic_array_create(struct sds_space_managed_dynamic_array *create, size_t type_size, sds_dynamic_array_index_t data_initial_capacity, sds_dynamic_array_index_t queue_initial_capacity);
void sds_space_managed_dynamic_array_free(struct sds_space_managed_dynamic_array *sm);
int sds_space_managed_dynamic_array_add(struct sds_space_managed_dynamic_array *sm, sds_dynamic_array_index_t *index, size_t type_size);
int sds_space_managed_dynamic_array_delete(struct sds_space_managed_dynamic_array *sm, sds_dynamic_array_index_t index);
void *sds_space_managed_dynamic_array_get(struct sds_space_managed_dynamic_array *sm, sds_dynamic_array_index_t index, size_t type_size);
struct sds_id_dynamic_array{
  struct sds_space_managed_dynamic_array id_to_index;
  struct sds_dynamic_array_header header;
  sds_dynamic_array_index_t *index_to_id_arr;
  void *data_arr;
  size_t type_size;
};
int sds_id_dynamic_array_create(struct sds_id_dynamic_array *create, size_t type_size, sds_dynamic_array_index_t data_initial_capacity, sds_dynamic_array_index_t id_initial_capacity, sds_dynamic_array_index_t queue_initial_capacity);
void sds_id_dynamic_array_free(struct sds_id_dynamic_array *id_dynamic_array);
int sds_id_dynamic_array_add(struct sds_id_dynamic_array *id_dynamic_array, sds_dynamic_array_index_t *id);
int sds_id_dynamic_array_delete(struct sds_id_dynamic_array *id_dynamic_array, sds_dynamic_array_index_t id);
void *sds_id_dynamic_array_get(struct sds_id_dynamic_array *id_dynamic_array, sds_dynamic_array_index_t id);
int sds_object_manager_create(struct sds_id_dynamic_array *create, sds_dynamic_array_index_t idarr_initial_capacity, sds_dynamic_array_index_t id_initial_capacity, sds_dynamic_array_index_t queue_initial_capacity);
void sds_object_manager_free(struct sds_id_dynamic_array *object_manager);
struct sds_id_dynamic_array *sds_object_manager_container_get(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t container_id);
int sds_object_manager_container_add(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t *container_id, size_t type_size, sds_dynamic_array_index_t dynamic_arrayta_initial_capacity, sds_dynamic_array_index_t id_initial_capacity, sds_dynamic_array_index_t index_initial_capacity);
int sds_object_manager_container_delete(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t container_id);
void *sds_object_manager_object_get(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t container_id, sds_dynamic_array_index_t object_id);
int sds_object_manager_object_add(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t container_id, sds_dynamic_array_index_t *object_id);
int sds_object_manager_object_delete(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t container_id, sds_dynamic_array_index_t object_id);
#endif