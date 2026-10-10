#include <stdlib.h>
#include <string.h>
#include <dynamic_array.h>
#include <object_manager.h>
// sds_sm_da
int sds_sm_da_create(struct sds_sm_da *create, size_t type_size, sds_da_index_t data_initial_capacity, sds_da_index_t queue_initial_capacity)
{
  if (sds_da_create(&(create->data_arr), type_size, data_initial_capacity))
  {
    return 1;
  }
  if (sds_da_create(&(create->queue_arr), sizeof(sds_da_index_t), queue_initial_capacity))
  {
    sds_da_free(create->data_arr);
    return 1;
  }
  return 0;
}
void sds_sm_da_free(struct sds_sm_da *sm)
{
  sds_da_free(sm->data_arr);
  sds_da_free(sm->queue_arr);
}
int sds_sm_da_add(struct sds_sm_da *sm, sds_da_index_t *index, size_t type_size)
{
  if (sds_da_get_size(sm->queue_arr) == 0)
  {
    if (sds_da_add((&sm->data_arr), 1, type_size))
    {
      return 1;
    }
    (*index) = sds_da_get_size(sm->data_arr) - 1;
  }
  else
  {
    (*index) = sm->queue_arr[sds_da_get_size(sm->queue_arr) - 1];
    sds_da_pop(sm->queue_arr);
  }
  return 0;
}
int sds_sm_da_delete(struct sds_sm_da *sm, sds_da_index_t index)
{
  if (sds_da_add(&(sm->queue_arr), 1, sizeof(sds_da_index_t)))
  {
    return 1;
  }
  sm->queue_arr[(sds_da_get_size(sm->queue_arr) - 1)] = index;
  return 0;
}
void *sds_sm_da_get(struct sds_sm_da *sm, sds_da_index_t index, size_t type_size)
{
  return (sds_da_get(sm->data_arr, type_size, index));
}
// sds_id_da
int sds_id_da_create(struct sds_id_da *create, size_t type_size, sds_da_index_t data_initial_capacity, sds_da_index_t id_initial_capacity, sds_da_index_t queue_initial_capacity)
{
  create->type_size = type_size;
  create->header.capacity = data_initial_capacity;
  create->header.size = 0;
  if (sds_da_sync_create(&(create->data_arr), type_size, &(create->header)))
  {
    return 1;
  }
  if (sds_da_sync_create(&(create->index_to_id_arr), sizeof(sds_da_index_t), &(create->header)))
  {
    sds_da_sync_free(create->data_arr);
    return 1;
  }
  if (sds_sm_da_create(&(create->id_to_index), sizeof(sds_da_index_t), id_initial_capacity, queue_initial_capacity))
  {
    sds_da_sync_free(create->index_to_id_arr);
    sds_da_sync_free(create->data_arr);
    return 1;
  }
  return 0;
}
void sds_id_da_free(struct sds_id_da *id_da)
{
  sds_sm_da_free(&(id_da->id_to_index));
  sds_da_sync_free(id_da->data_arr);
  sds_da_sync_free(id_da->index_to_id_arr);
}
int sds_id_da_add(struct sds_id_da *id_da, sds_da_index_t *id)
{
  if (sds_sm_da_add(&(id_da->id_to_index), id, sizeof(sds_da_index_t)))
  {
    return 1;
  }
  sds_da_sync_add(&(id_da->header), 1);
  if (sds_da_sync_reallocate(&(id_da->index_to_id_arr), id_da->header.capacity, sizeof(sds_da_index_t)))
  {
    return 1;
  }
  if (sds_da_sync_reallocate(&(id_da->data_arr), id_da->header.capacity, id_da->type_size))
  {
    return 1;
  }

  ((sds_da_index_t *)id_da->id_to_index.data_arr)[*id] = id_da->header.size - 1;
  id_da->index_to_id_arr[(id_da->header.size - 1)] = *id;
  return 0;
}
int sds_id_da_delete(struct sds_id_da *id_da, sds_da_index_t id)
{
  sds_da_index_t delete_index = ((sds_da_index_t *)id_da->id_to_index.data_arr)[id];
  sds_da_index_t last_index = id_da->header.size - 1;
  if (!(delete_index == last_index))
  {
    memcpy(sds_da_get(id_da->data_arr, id_da->type_size, delete_index), sds_da_get(id_da->data_arr, id_da->type_size, last_index), id_da->type_size);
    sds_da_index_t last_id = id_da->index_to_id_arr[last_index];
    id_da->index_to_id_arr[delete_index] = last_id;
    ((sds_da_index_t *)id_da->id_to_index.data_arr)[last_id] = delete_index;
  }
  if (sds_sm_da_delete(&(id_da->id_to_index), id))
  {
    return 1;
  }
  sds_da_sync_pop(&(id_da->header));
  return 0;
}
void *sds_id_da_get(struct sds_id_da *id_da, sds_da_index_t id)
{
  return sds_da_get(id_da->data_arr, id_da->type_size, ((sds_da_index_t *)id_da->id_to_index.data_arr)[id]);
}

// sds_om
int sds_om_create(struct sds_id_da *create, sds_da_index_t idarr_initial_capacity, sds_da_index_t id_initial_capacity, sds_da_index_t queue_initial_capacity)
{
  if (sds_id_da_create(create, sizeof(struct sds_id_da), idarr_initial_capacity, id_initial_capacity, queue_initial_capacity))
  {
    return 1;
  }
}
void sds_om_free(struct sds_id_da *om)
{
  for (size_t i = 0; i < om->header.size; i++)
  {
    sds_id_da_free(&((struct sds_id_da *)om->data_arr)[i]);
  }
  sds_id_da_free(om);
}
struct sds_id_da *sds_om_container_get(struct sds_id_da *om, sds_da_index_t container_id)
{
  return ((struct sds_id_da *)sds_id_da_get(om, container_id));
}
int sds_om_container_add(struct sds_id_da *om, sds_da_index_t *container_id, size_t type_size, sds_da_index_t data_initial_capacity, sds_da_index_t id_initial_capacity, sds_da_index_t index_initial_capacity)
{
  if (sds_id_da_add(om, container_id))
  {
    return 1;
  }
  if (sds_id_da_create(sds_om_container_get(om, *container_id), type_size, data_initial_capacity, id_initial_capacity, index_initial_capacity))
  {
    return 1;
  }
  return 0;
}
int sds_om_container_delete(struct sds_id_da *om, sds_da_index_t container_id)
{
  sds_id_da_free(sds_om_container_get(om, container_id));
  if (sds_id_da_delete(om, container_id))
  {
    return 1;
  }
  return 0;
}
void *sds_om_object_get(struct sds_id_da *om, sds_da_index_t container_id, sds_da_index_t object_id)
{
  return sds_id_da_get(sds_om_container_get(om, container_id), object_id);
}
int sds_om_object_add(struct sds_id_da *om, sds_da_index_t container_id, sds_da_index_t *object_id)
{
  if (sds_id_da_add((struct sds_id_da *)sds_id_da_get(om, container_id), object_id))
  {
    return 1;
  }
  return 0;
}
int sds_om_object_delete(struct sds_id_da *om, sds_da_index_t container_id, sds_da_index_t object_id)
{
  if (sds_id_da_delete(sds_om_container_get(om, container_id), object_id))
  {
    return 1;
  }
  return 0;
}