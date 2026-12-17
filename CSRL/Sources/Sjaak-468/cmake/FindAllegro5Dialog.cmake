# Find Allegro 5

if(ALLEGRO5DIALOG_INCLUDE_DIR)
    # Already in cache, be silent
    set(ALLEGRO5DIALOG_FIND_QUIETLY TRUE)
endif(ALLEGRO5DIALOG_INCLUDE_DIR)

include(FindPkgConfig)

pkg_search_module(ALLEGRO5DIALOG allegro_dialog-5.0 allegro_dialog-debug-5.0 allegro_dialog-4.9 allegro_dialog-debug-4.9)

mark_as_advanced(ALLEGRO5DIALOG_CFLAGS ALLEGRO5DIALOG_LDFLAGS ALLEGRO5DIALOG_LIBRARIES ALLEGRO5DIALOG_INCLUDE_DIRS)

