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

    ALLEGRO_FONT* label_font = al_load_ttf_font("assets/jersey 93.ttf", 40, 0);
    if (!label_font) {
        printf("Failed to load label font: assets/jersey 93.ttf\n");
        al_destroy_font(font);
        al_destroy_display(display);
        return 1;
    }

    ALLEGRO_FONT* player_font = al_load_ttf_font("assets/jersey 93.ttf", 75, 0);
    if (!player_font) {
        printf("Failed to load player chip font: assets/jersey 93.ttf\n");
        al_destroy_font(label_font);
        al_destroy_font(font);
        al_destroy_display(display);
        return 1;
    }

    if (!initialize_equity_calc()){
        printf("Failed to initialize equity calculator.\n");
        al_destroy_font(label_font);
        al_destroy_font(font);
        al_destroy_display(display);
        return 1;
    }

    //random time
    srand(time(NULL));

    //initialize variables
    Players players[NUMBER_OF_PLAYERS] = {};
    Community community;
    int card_pointer = 0;
    int round = 0;
    char player_name[256] = "Player";
    int int_card_array[DECK_SIZE] = {};
    int sb_pos = rand() % NUMBER_OF_PLAYERS;
    int play_pos = sb_pos + 2;
    

    al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);
    ALLEGRO_BITMAP* main_card_array[DECK_SIZE] = {};
    ALLEGRO_BITMAP* card_back = nullptr;

    card_back = al_load_bitmap("cards/card_back.png");
    if (!card_back) {
        printf("Failed to load card back image: cards/card_back.png\n");
        al_destroy_font(player_font);
        al_destroy_font(label_font);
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
    al_register_event_source(event_queue, al_get_keyboard_event_source());

    int option_selected;
    while (option_selected != 1){

        option_selected = title_screen(event_queue, ev, font);
        if (option_selected == 0){
            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
        }
        if (option_selected == 2){
            int menu_selection = option_screen(event_queue, ev, font);
            if (menu_selection == 0){
                end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
            }
            if (menu_selection == 1 && !name_change(event_queue, ev, font, player_name)){
                end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
            }
            if (menu_selection == 2){
                option_selected = 1;
            }
        }
    }
    shuffle_cards(main_card_array, int_card_array);
    deal_cards(players, community, int_card_array, card_pointer);

    float equity = calculate_equity(players, community, int_card_array, 0, round);
    printf("Player 0 equity: %.2f%%\n", equity);
    /*****************************END OF SETUP******************************/

    /*****************************START OF RUNNING LOOP*******************************/
    bool running = true;

    int pot_total = 0;
    int call_amount = 0;
    while (running){


        //clear to background and wait for event
        al_clear_to_color(bgColour);
        al_wait_for_event(event_queue, &ev);
        display_background(font, label_font, player_name);
        display_hands(players, community, main_card_array, card_back, round);
        display_chips(players, font, player_font);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
        }

        if (button_pressed(ev, 2120, 1310, 2320, 1420)){
            //output for the call button being pressed, will be replaced with the actual logic later
            printf("Call button pressed\n");
            pot_total += call_amount;
            round++;
            call_amount = 0;

        }

        if (button_pressed(ev, 2340, 1310, 2540, 1420)){
            printf("Fold button pressed\n");
            round++;
            call_amount = 0;

            continue;
        }

        if (button_pressed(ev, 1900, 1310, 2100, 1420)){
            printf("Raise button pressed\n");

            int raise_amount;
            get_raise_amount(event_queue, ev, label_font, font, players[0].chips, raise_amount, pot_total);

            players[0].chips -= raise_amount;
            call_amount += raise_amount;
            pot_total += raise_amount;
            round++;
            call_amount = 0;

            

        }

        //resetting the table after 3 rounds of betting, 
        if (round > 3){
            round = 0;
            next_hand(players, community, main_card_array, int_card_array, card_pointer);
            sb_pos++;
            if (sb_pos >= NUMBER_OF_PLAYERS){
                sb_pos = 0;
            }
            pot_total = 0;
        }

        //button logic for the menu button, 
        if (button_pressed(ev, 2305, 50, 2535, 150)){
            int menu_selection = option_screen(event_queue, ev, font);
            if (menu_selection == 0){
                end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
            }
            if (menu_selection == 1 && !name_change(event_queue, ev, font, player_name)){
                end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
            }
            if (menu_selection == 2){
                running = false;
            }
        }

        //Diplaying the pot total on the screen
        al_draw_textf(font, al_map_rgb(255, 255, 255), 1280, 200, ALLEGRO_ALIGN_CENTRE, "Pot: $%d", pot_total);
        

        //call the bots to make their moves here, will be replaced with actual logic later


        if (running){
            al_flip_display();
        }
        }

    end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
    return 0;
}