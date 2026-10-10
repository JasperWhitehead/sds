build/libsds.a: build/dynamic_array.o build/object_manager.o
	ar rcs build/libsds.a build/dynamic_array.o build/object_manager.o

build/dynamic_array.o: src/dynamic_array.c include/dynamic_array.h include/macros.h
	mkdir -p build
	gcc src/dynamic_array.c -Iinclude -c -obuild/dynamic_array.o -Wno-free-nonheap-object

build/object_manager.o: src/object_manager.c include/object_manager.h include/macros.h
	mkdir -p build
	gcc src/object_manager.c -Iinclude -c -obuild/object_manager.o -Wno-free-nonheap-object

clean:
	rm -r build