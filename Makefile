build/libsds.a: build/sds_dynamic_array.o build/sds_object_manager.o
	ar rcs build/libsds.a build/sds_dynamic_array.o build/sds_object_manager.o

build/sds_dynamic_array.o: src/sds_dynamic_array.c include/sds_dynamic_array.h include/sds_macros.h
	mkdir -p build
	gcc src/sds_dynamic_array.c -Iinclude -c -obuild/sds_dynamic_array.o -Wno-free-nonheap-object

build/sds_object_manager.o: src/sds_object_manager.c include/sds_object_manager.h include/sds_macros.h
	mkdir -p build
	gcc src/sds_object_manager.c -Iinclude -c -obuild/sds_object_manager.o -Wno-free-nonheap-object

clean:
	rm -r build