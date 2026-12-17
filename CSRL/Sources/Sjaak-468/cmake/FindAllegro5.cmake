# Find Allegro 5

if(ALLEGRO5_INCLUDE_DIR)
    # Already in cache, be silent
    set(ALLEGRO5_FIND_QUIETLY TRUE)
endif(ALLEGRO5_INCLUDE_DIR)

include(FindPkgConfig)

pkg_search_module(ALLEGRO5 allegro-5.0 allegro-debug-5.0 allegro-4.9 allegro-debug-4.9)

#message(STATUS "include:    ${ALLEGRO5_INCLUDE_DIRS}")
#message(STATUS "link flags: ${ALLEGRO5_LDFLAGS}")
#message(STATUS "cflags:     ${ALLEGRO5_CFLAGS}")
#message(STATUS "lib dir:    ${ALLEGRO5_LIBRARY_DIRS}")

mark_as_advanced(ALLEGRO5_CFLAGS ALLEGRO5_LDFLAGS ALLEGRO5_LIBRARIES ALLEGRO5_INCLUDE_DIRS)

