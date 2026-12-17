# Find Allegro 5

if(ALLEGRO5MAIN_INCLUDE_DIR)
    # Already in cache, be silent
    set(ALLEGRO5MAIN_FIND_QUIETLY TRUE)
endif(ALLEGRO5MAIN_INCLUDE_DIR)

include(FindPkgConfig)

pkg_search_module(ALLEGRO5MAIN allegro_main-5.0 allegro_main-debug-5.0 allegro_main-4.9 allegro_main-debug-4.9)

mark_as_advanced(ALLEGRO5MAIN_CFLAGS ALLEGRO5MAIN_LDFLAGS ALLEGRO5MAIN_LIBRARIES ALLEGRO5MAIN_INCLUDE_DIRS)

