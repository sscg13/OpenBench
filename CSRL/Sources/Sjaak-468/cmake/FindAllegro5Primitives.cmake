# Find Allegro 5

if(ALLEGRO5PRIMITIVES_INCLUDE_DIR)
    # Already in cache, be silent
    set(ALLEGRO5PRIMITIVES_FIND_QUIETLY TRUE)
endif(ALLEGRO5PRIMITIVES_INCLUDE_DIR)

include(FindPkgConfig)

pkg_search_module(ALLEGRO5PRIMITIVES allegro_primitives-5.0 allegro_primitives-debug-5.0 allegro_primitives-4.9 allegro_primitives-debug-4.9)

mark_as_advanced(ALLEGRO5PRIMITIVES_CFLAGS ALLEGRO5PRIMITIVES_LDFLAGS ALLEGRO5PRIMITIVES_LIBRARIES ALLEGRO5PRIMITIVES_INCLUDE_DIRS)

