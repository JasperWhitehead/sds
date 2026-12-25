#include <stdio.h>
#include <sds_dynamic_array.h>
#include <sds_object_manager.h>


int main(int argc, char **argv)
{
  {
    printf("dynamic_array\n");
    int *arr;
    sds_dynamic_array_create(&arr, sizeof(int), 0);
    if (sds_dynamic_array_add(&arr, 9, sizeof(int)))
    {
      return 1;
    }
    for (size_t i = 0; i < sds_dynamic_array_get_size(arr); i++)
    {
      arr[i] = i;
    }
    sds_dynamic_array_pop(arr);
    
    
    if (sds_dynamic_array_add(&arr, 12, sizeof(int)))
    {
      return 1;
    }
    for (size_t i = sds_dynamic_array_get_size(arr) - (12 + 1); i < sds_dynamic_array_get_size(arr); i++)
    {
      arr[i] = i;
    }

    for (size_t i = 0; i < sds_dynamic_array_get_size(arr); i++)
    {
      printf("%d\n", arr[i]);
    }

    sds_dynamic_array_free(arr);
  }
  
  {
    printf("dynamic_array_sync\n");
    int *sarr;
    int *barr;
    struct sds_dynamic_array_header header = {.capacity = 0, .size = 0};
    sds_dynamic_array_sync_create(&sarr, sizeof(int), &header);
    sds_dynamic_array_sync_create(&barr, sizeof(int), &header);

    sds_dynamic_array_sync_add(&header, 10);
    sds_dynamic_array_sync_reallocate(&sarr, header.capacity, sizeof(int));
    sds_dynamic_array_sync_reallocate(&barr, header.capacity, sizeof(int));
    for (size_t i = 0; i < header.size; i++)
    {
      sarr[i] = i;
      barr[i] = i;
    }
    for (size_t i = 0; i < header.size; i++)
    {
      printf("sarr: %d, barr: %d\n", sarr[i], barr[i]);
    }
  }
  
  {
    printf("sm\n");
    struct sds_space_managed_dynamic_array sm;
    sds_space_managed_dynamic_array_create(&sm, sizeof(int), 0, 0);
    sds_dynamic_array_index_t index;
    for (size_t i = 0; i < 9; i++)
    {
      sds_space_managed_dynamic_array_add(&sm, &index, sizeof(int));
      (*(int *)sds_space_managed_dynamic_array_get(&sm, index, sizeof(int))) = i;
    }
    sds_space_managed_dynamic_array_delete(&sm, 4);
    sds_space_managed_dynamic_array_delete(&sm, 8);
    sds_space_managed_dynamic_array_delete(&sm, 2);

    for (size_t i = 9; i < 14; i++)
    {
      sds_space_managed_dynamic_array_add(&sm, &index, sizeof(int));
      (*(int *)sds_space_managed_dynamic_array_get(&sm, index, sizeof(int))) = i;
    }
    for (size_t i = 0; i < sds_dynamic_array_get_size(sm.data_arr); i++)
    {
      printf("%d\n", *(int *)sds_space_managed_dynamic_array_get(&sm, i, sizeof(int)));
    }
    sds_space_managed_dynamic_array_free(&sm);
  }
  
  {
    printf("id_dynamic_array\n");
    struct sds_id_dynamic_array id_dynamic_array;
    if (sds_id_dynamic_array_create(&id_dynamic_array, sizeof(int), 1, 1, 1))
    {
      printf("id_dynamic_array create error");
      return 1;
    }

    sds_dynamic_array_index_t id;
    for (size_t i = 0; i < 10; i++)
    {
        
      if (sds_id_dynamic_array_add(&id_dynamic_array, &id))
      {
        printf("id_dynamic_array add error");
        return 1;
      }
      (*(int *)sds_id_dynamic_array_get(&id_dynamic_array, id)) = i;
    }
    sds_id_dynamic_array_delete(&id_dynamic_array, 5);

    for (size_t i = 0; i < id_dynamic_array.header.size; i++)
    {
      printf("%d\n", (*(int *)sds_id_dynamic_array_get(&id_dynamic_array, i)));
    }

    sds_id_dynamic_array_free(&id_dynamic_array);
  }

  {
    printf("object_manager\n");
    
    struct sds_id_dynamic_array object_manager;
    if (sds_object_manager_create(&object_manager, 0, 0, 0))
    {
      return 1;
    }
    sds_dynamic_array_index_t int_c_id;
    sds_object_manager_container_add(&object_manager, &int_c_id, sizeof(int), 0, 0, 0);
    
    sds_dynamic_array_index_t int_o_id;
    for (size_t i = 0; i < 10; i++)
    {
      if (sds_id_dynamic_array_add(sds_object_manager_container_get(&object_manager, int_c_id), &int_o_id))
      {
        return 1;
      }
      *(int *)sds_object_manager_object_get(&object_manager, int_c_id, int_o_id) = i;
    }

    sds_object_manager_object_delete(&object_manager, int_c_id, 4);

    for (size_t i = 0; i < sds_object_manager_container_get(&object_manager, int_c_id)->header.size; i++)
    {
      printf("%d\n", ((int *)(sds_object_manager_container_get(&object_manager, int_c_id)->data_arr))[i]);
    }
    sds_object_manager_free(&object_manager);
  }
  return 0;
}