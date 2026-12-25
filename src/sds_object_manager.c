#include <stdlib.h>
#include <string.h>
#include <sds_dynamic_array.h>
#include <sds_object_manager.h>
int sds_space_managed_dynamic_array_create(struct sds_space_managed_dynamic_array *create, size_t type_size, sds_dynamic_array_index_t data_initial_capacity, sds_dynamic_array_index_t queue_initial_capacity){
  if (sds_dynamic_array_create(&(create->data_arr), type_size, data_initial_capacity)){
    return 1;
  }
  if (sds_dynamic_array_create(&(create->queue_arr), sizeof(sds_dynamic_array_index_t), queue_initial_capacity)){
    sds_dynamic_array_free(create->data_arr);
    return 1;
  }
  return 0;
}
void sds_space_managed_dynamic_array_free(struct sds_space_managed_dynamic_array *sm){
  sds_dynamic_array_free(sm->data_arr);
  sds_dynamic_array_free(sm->queue_arr);
}
int sds_space_managed_dynamic_array_add(struct sds_space_managed_dynamic_array *sm, sds_dynamic_array_index_t *index, size_t type_size){
  if (sds_dynamic_array_get_size(sm->queue_arr) == 0){
    if (sds_dynamic_array_add((&sm->data_arr), 1, type_size)){
      return 1;
    }
    (*index) = sds_dynamic_array_get_size(sm->data_arr) - 1;
  }
  else{
    (*index) = sm->queue_arr[sds_dynamic_array_get_size(sm->queue_arr) - 1];
    sds_dynamic_array_pop(sm->queue_arr);
  }
  return 0;
}
int sds_space_managed_dynamic_array_delete(struct sds_space_managed_dynamic_array *sm, sds_dynamic_array_index_t index){
  if (sds_dynamic_array_add(&(sm->queue_arr), 1, sizeof(sds_dynamic_array_index_t))){
    return 1;
  }
  sm->queue_arr[(sds_dynamic_array_get_size(sm->queue_arr) - 1)] = index;
  return 0;
}
void *sds_space_managed_dynamic_array_get(struct sds_space_managed_dynamic_array *sm, sds_dynamic_array_index_t index, size_t type_size){
  return (sds_dynamic_array_get(sm->data_arr, type_size, index));
}
int sds_id_dynamic_array_create(struct sds_id_dynamic_array *create, size_t type_size, sds_dynamic_array_index_t data_initial_capacity, sds_dynamic_array_index_t id_initial_capacity, sds_dynamic_array_index_t queue_initial_capacity){
  create->type_size = type_size;
  create->header.capacity = data_initial_capacity;
  create->header.size = 0;
  if (sds_dynamic_array_sync_create(&(create->data_arr), type_size, &(create->header))){
    return 1;
  }
  if (sds_dynamic_array_sync_create(&(create->index_to_id_arr), sizeof(sds_dynamic_array_index_t), &(create->header))){
    sds_dynamic_array_sync_free(create->data_arr);
    return 1;
  }
  if (sds_space_managed_dynamic_array_create(&(create->id_to_index), sizeof(sds_dynamic_array_index_t), id_initial_capacity, queue_initial_capacity)){
    sds_dynamic_array_sync_free(create->index_to_id_arr);
    sds_dynamic_array_sync_free(create->data_arr);
    return 1;
  }
  return 0;
}
void sds_id_dynamic_array_free(struct sds_id_dynamic_array *id_dynamic_array){
  sds_space_managed_dynamic_array_free(&(id_dynamic_array->id_to_index));
  sds_dynamic_array_sync_free(id_dynamic_array->data_arr);
  sds_dynamic_array_sync_free(id_dynamic_array->index_to_id_arr);
}
int sds_id_dynamic_array_add(struct sds_id_dynamic_array *id_dynamic_array, sds_dynamic_array_index_t *id){
  if (sds_space_managed_dynamic_array_add(&(id_dynamic_array->id_to_index), id, sizeof(sds_dynamic_array_index_t))){
    return 1;
  }
  sds_dynamic_array_sync_add(&(id_dynamic_array->header), 1);
  if (sds_dynamic_array_sync_reallocate(&(id_dynamic_array->index_to_id_arr), id_dynamic_array->header.capacity, sizeof(sds_dynamic_array_index_t))){
    return 1;
  }
  if (sds_dynamic_array_sync_reallocate(&(id_dynamic_array->data_arr), id_dynamic_array->header.capacity, id_dynamic_array->type_size)){
    return 1;
  }
  ((sds_dynamic_array_index_t *)id_dynamic_array->id_to_index.data_arr)[*id] = id_dynamic_array->header.size - 1;
  id_dynamic_array->index_to_id_arr[(id_dynamic_array->header.size - 1)] = *id;
  return 0;
}
int sds_id_dynamic_array_delete(struct sds_id_dynamic_array *id_dynamic_array, sds_dynamic_array_index_t id){
  sds_dynamic_array_index_t delete_index = ((sds_dynamic_array_index_t *)id_dynamic_array->id_to_index.data_arr)[id];
  sds_dynamic_array_index_t last_index = id_dynamic_array->header.size - 1;
  if (!(delete_index == last_index)){
    memcpy(sds_dynamic_array_get(id_dynamic_array->data_arr, id_dynamic_array->type_size, delete_index), sds_dynamic_array_get(id_dynamic_array->data_arr, id_dynamic_array->type_size, last_index), id_dynamic_array->type_size);
    sds_dynamic_array_index_t last_id = id_dynamic_array->index_to_id_arr[last_index];
    id_dynamic_array->index_to_id_arr[delete_index] = last_id;
    ((sds_dynamic_array_index_t *)id_dynamic_array->id_to_index.data_arr)[last_id] = delete_index;
  }
  if (sds_space_managed_dynamic_array_delete(&(id_dynamic_array->id_to_index), id)){
    return 1;
  }
  sds_dynamic_array_sync_pop(&(id_dynamic_array->header));
  return 0;
}
void *sds_id_dynamic_array_get(struct sds_id_dynamic_array *id_dynamic_array, sds_dynamic_array_index_t id){
  return sds_dynamic_array_get(id_dynamic_array->data_arr, id_dynamic_array->type_size, ((sds_dynamic_array_index_t *)id_dynamic_array->id_to_index.data_arr)[id]);
}
int sds_object_manager_create(struct sds_id_dynamic_array *create, sds_dynamic_array_index_t idarr_initial_capacity, sds_dynamic_array_index_t id_initial_capacity, sds_dynamic_array_index_t queue_initial_capacity){
  if (sds_id_dynamic_array_create(create, sizeof(struct sds_id_dynamic_array), idarr_initial_capacity, id_initial_capacity, queue_initial_capacity)){
    return 1;
  }
}
void sds_object_manager_free(struct sds_id_dynamic_array *object_manager){
  for (size_t i = 0; i < object_manager->header.size; i++){
    sds_id_dynamic_array_free(&((struct sds_id_dynamic_array *)object_manager->data_arr)[i]);
  }
  sds_id_dynamic_array_free(object_manager);
}
struct sds_id_dynamic_array *sds_object_manager_container_get(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t container_id){
  return ((struct sds_id_dynamic_array *)sds_id_dynamic_array_get(object_manager, container_id));
}
int sds_object_manager_container_add(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t *container_id, size_t type_size, sds_dynamic_array_index_t data_initial_capacity, sds_dynamic_array_index_t id_initial_capacity, sds_dynamic_array_index_t index_initial_capacity){
  if (sds_id_dynamic_array_add(object_manager, container_id)){
    return 1;
  }
  if (sds_id_dynamic_array_create(sds_object_manager_container_get(object_manager, *container_id), type_size, data_initial_capacity, id_initial_capacity, index_initial_capacity)){
    return 1;
  }
  return 0;
}
int sds_object_manager_container_delete(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t container_id){
  sds_id_dynamic_array_free(sds_object_manager_container_get(object_manager, container_id));
  if (sds_id_dynamic_array_delete(object_manager, container_id)){
    return 1;
  }
  return 0;
}
void *sds_object_manager_object_get(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t container_id, sds_dynamic_array_index_t object_id){
  return sds_id_dynamic_array_get(sds_object_manager_container_get(object_manager, container_id), object_id);
}
int sds_object_manager_object_add(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t container_id, sds_dynamic_array_index_t *object_id){
  if (sds_id_dynamic_array_add((struct sds_id_dynamic_array *)sds_id_dynamic_array_get(object_manager, container_id), object_id)){
    return 1;
  }
  return 0;
}
int sds_object_manager_object_delete(struct sds_id_dynamic_array *object_manager, sds_dynamic_array_index_t container_id, sds_dynamic_array_index_t object_id){
  if (sds_id_dynamic_array_delete(sds_object_manager_container_get(object_manager, container_id), object_id)){
    return 1;
  }
  return 0;
}