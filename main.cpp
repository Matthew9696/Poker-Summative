#include <stdio.h>
#include <math.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include "setup.hpp"

int main(int argc, char **argv){

    /*****************************SETUP*********************************/

    //random time
    srand(time(NULL));

    //players struct
    Players players[NUMBER_OF_PLAYERS];

    //initialize diplay and main matrix to be used
    ALLEGRO_DISPLAY* display = nullptr;
    ALLEGRO_BITMAP* main_card_array[DECK_SIZE] = {};
    int int_card_array[DECK_SIZE] = {};
    for (int i = 0; i < DECK_SIZE; i++){
        int_card_array[i] = i;
    }


    //make sure allegro initializes
    if (!initialize_allegro(display)) {
        printf("Error initializing allegro.\n");
        return 0;
    }

    //importing the card bitmaps into the matrix
    import_cards(main_card_array);

    //create event queue
    ALLEGRO_EVENT_QUEUE *event_queue = al_create_event_queue();
    ALLEGRO_EVENT ev;
    al_register_event_source(event_queue, al_get_display_event_source(display));
    al_register_event_source(event_queue, al_get_mouse_event_source());

    //create the title screen
    if (title_screen(event_queue, ev) == 1){
        end_game(display, main_card_array, event_queue, false);
    }

    shuffle_cards(main_card_array, int_card_array);
    /*****************************END OF SETUP******************************/

    /*****************************START OF RUNNING LOOP*******************************/
    bool running = true;
    while (running){

        //clear to background and wait for event
        al_clear_to_color(bgColour);
        al_wait_for_event(event_queue, &ev);

        //check for display close
        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
            end_game(display, main_card_array, event_queue, false);
        }

        //show frame
        al_flip_display();

    }
    /******************************END OF RUNNIG LOOP*******************************/

    end_game(display, main_card_array, event_queue, false);
    return 0;
}