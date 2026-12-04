#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include "setup.hpp"

int main(int argc, char **argv){

    /*****************************SETUP*********************************/

    //make sure allegro initializes
    ALLEGRO_DISPLAY* display = nullptr;
    if (!initialize_allegro(display)) {
        printf("Error initializing allegro.\n");
        return 0;
    }

    //initialize the font addonst
    al_init_font_addon();
    if (!al_init_ttf_addon()) {
        printf("Failed to initialize Allegro TTF addon.\n");
        al_destroy_display(display);
        return 1;
    }
    if (!al_init_primitives_addon()) {
        printf("Failed to initialize Allegro primitives addon.\n");
        al_destroy_display(display);
        return 1;
    }

    ALLEGRO_FONT* font = al_load_ttf_font("assets/jersey 93.ttf", 50, 0);
    if (!font) {
        printf("Failed to load font: assets/jersey 93.ttf\n");
        al_destroy_display(display);
        return 1;
    }

    ALLEGRO_FONT* player_font = al_load_ttf_font("assets/jersey 93.ttf", 75, 0);
    if (!player_font) {
        printf("Failed to load player chip font: assets/jersey 93.ttf\n");
        al_destroy_font(font);
        al_destroy_display(display);
        return 1;
    }

    //random time
    srand(time(NULL));

    //players struct
    Players players[NUMBER_OF_PLAYERS];
    Community community;
    int card_pointer = 0;
    int round = 3;
    //initialize diplay and main matrix to be used

    al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);
    ALLEGRO_BITMAP* main_card_array[DECK_SIZE] = {};
    ALLEGRO_BITMAP* card_back = nullptr;

    int int_card_array[DECK_SIZE] = {};

    card_back = al_load_bitmap("cards/card_back.png");
    if (!card_back) {
        printf("Failed to load card back image: cards/card_back.png\n");
        al_destroy_font(player_font);
        al_destroy_font(font);
        al_destroy_display(display);
        return 1;
    }

    //importing the card bitmaps into the matrix
    import_cards(main_card_array, int_card_array);

    //create event queue
    ALLEGRO_EVENT_QUEUE *event_queue = al_create_event_queue();
    ALLEGRO_EVENT ev;
    al_register_event_source(event_queue, al_get_display_event_source(display));
    al_register_event_source(event_queue, al_get_mouse_event_source());

    //create the title screen

    int option_selected = title_screen(event_queue, ev, font);
    if (option_selected == 0){
        end_game(display, card_back, main_card_array, event_queue, player_font, font, false);
    }
    else if (option_selected == 1){
        //start game
    }
    else if (option_selected == 2){
        //option menu
        if(option_screen(event_queue, ev, font) == 2){
            end_game(display, card_back, main_card_array, event_queue, player_font, font, false);
            return 0;
        }
    }

    shuffle_cards(main_card_array, int_card_array);
    deal_cards(players, community, int_card_array, card_pointer);
    /*****************************END OF SETUP******************************/

    /*****************************START OF RUNNING LOOP*******************************/
    bool running = true;

    while (running){

        //clear to background and wait for event
        al_clear_to_color(bgColour);
        al_wait_for_event(event_queue, &ev);
        display_background(font);
        display_hands(players, community, main_card_array, card_back, round);
        display_chips(players, font, player_font);
    
        //check for display close
        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
            end_game(display, card_back, main_card_array, event_queue, player_font, font, false);
        }

        if (button_pressed(ev, 2120, 1310, 2320, 1420)){
            //output for the call button being pressed, will be replaced with the actual logic later
            printf("Call button pressed\n");
        }

        if (button_pressed(ev, 2340, 1310, 2540, 1420)){
            printf("Fold button pressed\n");
        }

        if (button_pressed(ev, 1900, 1310, 2100, 1420)){
            printf("Raise button pressed\n");
        }
        //show frame
        al_flip_display();

    }
    /******************************END OF RUNNIG LOOP*******************************/

    end_game(display, card_back, main_card_array, event_queue, player_font, font, false);
    return 0;
}