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
    int play_pos = (sb_pos + 2) % NUMBER_OF_PLAYERS;
    int pot_total = 0;
    int raise_amount = 0;
    int prev_action = 0;
    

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

    //title screen while loop
    int option_selected = -1;
    while (option_selected != 1){

        option_selected = title_screen(event_queue, ev, font);
        //if they exit the game
        if (option_selected == 0){
            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
        }
        //if they select the options menu
        if (option_selected == 2){
            int menu_selection = option_screen(event_queue, ev, font);
            //if they select to exit game
            if (menu_selection == 0){
                end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
            }
            //if they select to change their name
            if (menu_selection == 1 && !name_change(event_queue, ev, font, player_name)){
                end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
            }
            //if they select option 2
            if (menu_selection == 2){
                option_selected = 1;
            }
        }
    }

    shuffle_cards(main_card_array, int_card_array);
    deal_cards(players, community, int_card_array, card_pointer);
    /*****************************END OF SETUP******************************/

    /*****************************START OF RUNNING LOOP*******************************/
    bool running = true;
    bool in_hand = true;
    
    while (running){

        while(in_hand){

            //draw and show the current table state

            //start at sb and do bot actions for each bot until the player, then wait for the player's action, then continue with the rest of the bots.
            int x = play_pos;
            int turn = 0;
            int call_amount = 0;
            while (turn < NUMBER_OF_PLAYERS){

                al_clear_to_color(bgColour);
                display_background(font, label_font, player_name, pot_total);
                display_hands(players, community, main_card_array, card_back, round);
                display_chips(players, font, player_font);
                al_flip_display();
                //if it's the player's turn, let him play his action
                if (x == 0){
                    //wait for player's turn
                    while (true){
                        al_wait_for_event(event_queue, &ev);

                        //Call/Check Button
                        if (button_pressed(ev, 2120, 1310, 2320, 1420)){
                            printf("Call button pressed\n");
                            if (call_amount == 0){
                                players[x].action_played = 1;
                                prev_action = players[x].action_played;
                            }

                            else if (call_amount < 0){
                                players[x].action_played = 2;
                                if (players[x].chips < call_amount){
                                    pot_total += players[x].chips;
                                    players[x].chips = 0;
                                }
                                else{
                                    players[x].chips -= call_amount;
                                    pot_total += call_amount;
                                }
                            }

                            //move chips to the pot
                            players[x].chips -= call_amount;
                            pot_total += call_amount;
                            break;
                        }
                        //Fold Button
                        if (button_pressed(ev, 2340, 1310, 2540, 1420)){
                            printf("Fold button pressed\n");
                            players[x].action_played = 0;
                            break;
                        }
                        //Raise Button
                        if (button_pressed(ev, 1900, 1310, 2100, 1420)){
                            get_raise_amount(players, community, main_card_array, player_name, card_back, player_font, round, event_queue, ev, label_font, font, players[x].chips, raise_amount, call_amount, pot_total);
                            printf("Raise button pressed\n");
                            players[x].action_played = 3;
                            prev_action = players[x].action_played;
                            break;
                        }

                        //Display Close
                        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
                            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
                        }

                        //Option Button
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

                    //end of player's turn while loop
                    }
                //end of player's turn if statement
                }

                //play bot action if it's not the player's turn
                else {

                    //make sure the bot hasn't folded
                    if (players[x].folded == true){
                        printf("Bot %d has already folded\n", x);
                    }

                    else{
                        int bot_equity = calculate_equity(players, community, int_card_array, x, round);
                        players[x].action_played = do_bot_action(players, x, bot_equity, sb_pos, prev_action, raise_amount, pot_total, call_amount);
                        if (prev_action < players[x].action_played){
                            prev_action = players[x].action_played;
                        }
                        printf("Bot %d action: %d\n", x, players[x].action_played);
                    }
                }

                //wait one second between player turns, but let the player close the display
                float end_time = al_get_time() + 1.0;
                while (true){
                    float remaining = end_time - al_get_time();
                    if (remaining <= 0){
                        break;
                    }
                    if (al_wait_for_event_timed(event_queue, &ev, remaining)){
                        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
                            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
                        }
                    }
                }

                //if someone raised, reset the turn counter
                if (players[x].action_played > 2){
                    turn = 0;
                }

                printf("Turns left: %d\n", 5 - turn);
                x = (x + 1) % NUMBER_OF_PLAYERS;
                turn++;
            //end of turn while loop
            }

            round++;
            play_pos = sb_pos;
            if (round >= 4){
                in_hand = false;
            }
        //end of in_hand while loop
        }

        //check hand type and get winner
        for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
            players[i].hand_type = check_hand_type(int_card_array, players, community, i);
        }

        int winner = get_winner(players);
        if (winner >= 0){
            printf("Winner: Player %d\n", winner);
            players[winner].chips += pot_total;
        }

        //wait three second between hands, but let the player close the display
        float end_time = al_get_time() + 3.0;
        while (true){
            float remaining = end_time - al_get_time();
            if (remaining <= 0){
                break;
            }
            if (al_wait_for_event_timed(event_queue, &ev, remaining)){
                if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
                    end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
                }
            }
        }

        //start the hand
        next_hand(players, community, main_card_array, int_card_array, card_pointer);
        in_hand = true;
        round = 0;
        sb_pos = (sb_pos + 1) % NUMBER_OF_PLAYERS;
        play_pos = (sb_pos + 2) % NUMBER_OF_PLAYERS;
        pot_total = 0;
        prev_action = 0;
    }

    end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, false);
    return 0;
}