#ifndef SDS_OBJECT_MANAGER_H
#define SDS_OBJECT_MANAGER_H

#include <stddef.h>
#include <macros.h>
#include <dynamic_array.h>

// sds_sm_da
// space managed dynamic array
struct sds_sm_da
{
  sds_da_index_t *queue_arr;
  void *data_arr;
};
 
int sds_sm_da_create(struct sds_sm_da *create, size_t type_size, sds_da_index_t data_initial_capacity, sds_da_index_t queue_initial_capacity);
void sds_sm_da_free(struct sds_sm_da *sm);
int sds_sm_da_add(struct sds_sm_da *sm, sds_da_index_t *index, size_t type_size);
int sds_sm_da_delete(struct sds_sm_da *sm, sds_da_index_t index);
void *sds_sm_da_get(struct sds_sm_da *sm, sds_da_index_t index, size_t type_size);

// sds_id_da
// id indexed dynamic array
struct sds_id_da
{
  struct sds_sm_da id_to_index;
  struct sds_da_header header;
  sds_da_index_t *index_to_id_arr;
  void *data_arr;
  size_t type_size;
};
int sds_id_da_create(struct sds_id_da *create, size_t type_size, sds_da_index_t data_initial_capacity, sds_da_index_t id_initial_capacity, sds_da_index_t queue_initial_capacity);
void sds_id_da_free(struct sds_id_da *id_da);

int sds_id_da_add(struct sds_id_da *id_da, sds_da_index_t *id);
int sds_id_da_delete(struct sds_id_da *id_da, sds_da_index_t id);

void *sds_id_da_get(struct sds_id_da *id_da, sds_da_index_t id);

// sds_om
// object manager

int sds_om_create(struct sds_id_da *create, sds_da_index_t idarr_initial_capacity, sds_da_index_t id_initial_capacity, sds_da_index_t queue_initial_capacity);
void sds_om_free(struct sds_id_da *om);

struct sds_id_da *sds_om_container_get(struct sds_id_da *om, sds_da_index_t container_id);
int sds_om_container_add(struct sds_id_da *om, sds_da_index_t *container_id, size_t type_size, sds_da_index_t data_initial_capacity, sds_da_index_t id_initial_capacity, sds_da_index_t index_initial_capacity);
int sds_om_container_delete(struct sds_id_da *om, sds_da_index_t container_id);

void *sds_om_object_get(struct sds_id_da *om, sds_da_index_t container_id, sds_da_index_t object_id);
int sds_om_object_add(struct sds_id_da *om, sds_da_index_t container_id, sds_da_index_t *object_id);
int sds_om_object_delete(struct sds_id_da *om, sds_da_index_t container_id, sds_da_index_t object_id);
#endif