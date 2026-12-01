#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include "setup.hpp"

//function to initialize allegro and create a display
bool initialize_allegro(ALLEGRO_DISPLAY*& display){

	// Initialize Allegro and check everything
    if (!al_init()) {
        printf("Failed to initialize Allegro.\n");
        return false;
    }

    if (!al_init_image_addon()) {
        printf("Failed to initialize Allegro image addon.\n");
        return false;
    }

    display = al_create_display(SCREEN_W, SCREEN_H);
    if (!display) {
        printf("Failed to create display.\n");
        return false;
    }

    //set window title
    al_set_window_title(display, "Summative Project: Poker");

    //install allegro addons for mouse and keyboard input
    al_install_mouse();
    al_install_keyboard();

    //successfull initialization
    return true;
}

//function to check if a button was clicked
bool button_pressed(ALLEGRO_EVENT event, int button_x, int button_y, int button_x2, int button_y2) {
    //check event type
    if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        int mouse_x = event.mouse.x;
        int mouse_y = event.mouse.y;

        //check to see if the mouse is inside the boundaries of the button
        if (mouse_x >= button_x && mouse_x <= button_x2 && mouse_y >= button_y && mouse_y <= button_y2) {
            return true;
        }
    }
    return false;
}

//start the game on the main screen
int title_screen(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev){
    
    //set screen and create boxes for buttons
    al_clear_to_color(bgColour);
    al_draw_filled_rectangle(1080, 500, 1480, 800, al_map_rgb(0, 0, 0));
    al_flip_display();

    //check to see if the button is pressed or if the display is closed
    while (true){
        al_wait_for_event(event_queue, &ev);
        if (button_pressed(ev, 1080, 500, 1480, 800)){
            printf("button pressed");
            return 0;
        }
        else if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
        }
    }
}

//function that ends the code
void end_game(ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_EVENT_QUEUE *event_queue, bool error){
    for(int i = 0; i < DECK_SIZE; i++){
        if (main_card_array[i]){
            al_destroy_bitmap(main_card_array[i]);
        }
    }
    al_destroy_display(display);
    al_destroy_event_queue(event_queue);
    if(error){
        exit(1);
    }
    else{exit(0);}
}