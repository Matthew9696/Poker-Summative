//Music from https://5226399-ost-grand-theft-auto-v.mp3.pm/song/88717331-welcome-to-los-santos/

#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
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
    
    ALLEGRO_SAMPLE *sample= al_load_sample("assets/main_theme.wav");
    
    if (!sample){
        printf( "Audio clip sample not loaded!\nX" );
        al_destroy_sample(sample);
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
    int prev_action = 0;
    int loses = 0;
    int folds = 0;
    int call_amount = 0;
    int ties_array[NUMBER_OF_PLAYERS];
    int wins_array[NUMBER_OF_PLAYERS];
    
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
        al_destroy_sample(sample);
        return 1;
    }

    //importing the card bitmaps into the matrix
    import_cards(main_card_array, int_card_array);
    al_play_sample(sample, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_LOOP, NULL);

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
            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
        }
        //if they select the options menu
        if (option_selected == 2){
            int menu_selection = option_screen(event_queue, ev, font);
            //if they select to exit game
            if (menu_selection == 0){
                end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
            }
            //if they select to change their name
            if (menu_selection == 1 && !name_change(event_queue, ev, font, player_name)){
                end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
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

        //make sure sb and bb aren't out
        if (players[sb_pos].out == true){
            for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
                if (players[sb_pos].out == true){
                    sb_pos = (sb_pos + 1) % NUMBER_OF_PLAYERS;
                    i = 0;
                }
            }
        }
        if (players[(sb_pos + 1) % NUMBER_OF_PLAYERS].out == true){
            for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
                if (players[(sb_pos + 1) % NUMBER_OF_PLAYERS].out == true){
                    sb_pos = (sb_pos + 1) % NUMBER_OF_PLAYERS;
                    i = 0;
                }
            }
        }

        for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
            players[i].tie_chips = players[i].chips;
        }

        //per hand setup
        players[sb_pos].chips -= 1;
        players[(sb_pos + 1) % NUMBER_OF_PLAYERS].chips -= 2;
        players[sb_pos].called = 1;
        players[(sb_pos + 1) % NUMBER_OF_PLAYERS].called = 2;
        players[sb_pos].raise_amount = 1;
        players[(sb_pos + 1) % NUMBER_OF_PLAYERS].raise_amount = 2;
        players[sb_pos].action_played = 2;
        players[(sb_pos + 1) % NUMBER_OF_PLAYERS].action_played = 2;
        pot_total += 3;
        call_amount = 2;
        players[sb_pos].raise_amount = 1;
        players[(sb_pos + 1) % NUMBER_OF_PLAYERS].raise_amount = 2;

        while(in_hand){

            //start at utg if preflop, else start at sb and do bot actions for each bot until the player, then wait for the player's action, then continue with the rest of the bots.
            int turn = 0;
            while (turn < NUMBER_OF_PLAYERS){

                //first frame of round
                al_clear_to_color(bgColour);
                display_background(players, font, label_font, player_name, pot_total, sb_pos, call_amount);
                display_hands(players, community, main_card_array, card_back, round);
                display_chips(players, font, player_font);
                display_action(players, label_font);
                al_flip_display();
                
                //if it's the player's turn, let him play his action
                if (play_pos == 0 && players[play_pos].folded == false && players[play_pos].chips > 0){
                    
                    //wait for player's turn
                    while (true){
                        al_wait_for_event(event_queue, &ev);

                        //Call/Check Button
                        if (button_pressed(ev, 2120, 1310, 2320, 1420)){
                            printf("Call / Check button pressed\n");
                            if (call_amount - players[play_pos].raise_amount <= 0){
                                players[play_pos].action_played = 1;
                                prev_action = players[play_pos].action_played;
                            }
                            else{
                                players[play_pos].action_played = 2;
                                prev_action = players[play_pos].action_played;
                            }

                            //move chips to the pot, only paying what hasn't already been put in this round
                            int to_call = call_amount - players[play_pos].raise_amount;
                            if (to_call > players[play_pos].chips){
                                to_call = players[play_pos].chips;
                            }
                            players[play_pos].chips -= to_call;
                            pot_total += to_call;
                            players[play_pos].raise_amount += to_call;
                            players[play_pos].called += to_call;
                            break;
                        }
                        //Fold Button
                        if (button_pressed(ev, 2340, 1310, 2540, 1420)){
                            printf("Fold button pressed\n");
                            players[play_pos].action_played = 0;
                            players[play_pos].folded = true;
                            break;
                        }
                        //Raise Button
                        if (button_pressed(ev, 1900, 1310, 2100, 1420)){
                            bool raise_check = get_raise_amount(players, community, display, main_card_array, player_name, card_back, player_font, round, event_queue, ev, label_font, font, (players[play_pos].chips - (call_amount - players[play_pos].raise_amount)), call_amount, pot_total, sb_pos, sample);
                            if (!raise_check){
                                printf("Raise cancelled; calling\n");
                                if (call_amount - players[play_pos].raise_amount <= 0){
                                    players[play_pos].action_played = 1;
                                    prev_action = players[play_pos].action_played;
                                }
                                else{
                                    players[play_pos].action_played = 2;
                                    int amount_to_call = call_amount - players[play_pos].raise_amount;
                                    if (amount_to_call > players[play_pos].chips){
                                        amount_to_call = players[play_pos].chips;
                                    }
                                    players[play_pos].chips -= amount_to_call;
                                    pot_total += amount_to_call;
                                    players[play_pos].called += amount_to_call;
                                    players[play_pos].raise_amount += amount_to_call;
                                    prev_action = players[play_pos].action_played;
                                }
                                break;
                            }
                            else{
                                printf("Raise button pressed\n");
                                players[play_pos].action_played = 3;
                                prev_action = players[play_pos].action_played;
                                break;
                            }
                        }

                        //Display Close
                        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
                            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
                        }

                        //Option Button
                        if (button_pressed(ev, 2305, 50, 2535, 150)){
                            int menu_selection = option_screen(event_queue, ev, font);
                            if (menu_selection == 0){
                                end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
                            }
                            if (menu_selection == 1){
                                if (!name_change(event_queue, ev, font, player_name)){
                                    end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
                                }
                            }

                            //return to the table after any menu choice
                            al_clear_to_color(bgColour);
                            display_background(players, font, label_font, player_name, pot_total, sb_pos, call_amount);
                            display_hands(players, community, main_card_array, card_back, round);
                            display_chips(players, font, player_font);
                            display_action(players, label_font);
                            al_flip_display();
                        }

                    //end of player's turn while loop
                    }
                //end of player's turn if statement
                }

                //an all-in player has no action to take; clear their old raise so it doesn't keep resetting the turn counter
                else if (play_pos == 0 && players[play_pos].folded == false){
                    players[play_pos].action_played = 1;
                }

                //play bot action if it's not the player's turn
                else if (play_pos != 0){
                    //make sure the bot hasn't folded
                    if (players[play_pos].folded == false && players[play_pos].out == false){

                        int bot_equity = calculate_equity(players, community, int_card_array, play_pos, round);
                        players[play_pos].action_played = do_bot_action(players, play_pos, bot_equity, sb_pos, prev_action, pot_total, call_amount, round);
                        if (prev_action < players[play_pos].action_played){
                            prev_action = players[play_pos].action_played;
                        }
                        printf("Bot %d action: %d\n", play_pos, players[play_pos].action_played);
                    }
                }

                //only wait if the player hasn't folded
                if (players[(play_pos + 1) % NUMBER_OF_PLAYERS].folded == false && players[(play_pos + 1) % NUMBER_OF_PLAYERS].out == false){

                    //wait one second between player turns, but let the player close the display
                    float end_time = al_get_time() + 1.0;
                    while (true){
                        float remaining = end_time - al_get_time();
                        if (remaining <= 0){
                            break;
                        }
                        if (al_wait_for_event_timed(event_queue, &ev, remaining)){
                            if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
                                end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
                            }
                        }
                    }
                }
                else if (players[0].folded){
                    while (al_get_next_event(event_queue, &ev)){
                        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
                            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
                        }
                    }
                }

                //if someone raised, reset the turn counter
                if (!players[play_pos].folded && players[play_pos].action_played > 2){
                    turn = 0;
                }

                al_clear_to_color(bgColour);
                display_background(players, font, label_font, player_name, pot_total, sb_pos, call_amount);
                display_hands(players, community, main_card_array, card_back, round);
                display_chips(players, font, player_font);
                display_action(players, label_font);
                al_flip_display();

                //make sure there are still at least 2 players in the hand
                folds = 0;
                for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
                    if (players[i].folded == true || players[i].out == true){
                        folds++;
                    }
                }
                if (folds == NUMBER_OF_PLAYERS - 1){
                    in_hand = false;
                    break;
                }
                play_pos = (play_pos + 1) % NUMBER_OF_PLAYERS;
                turn++;
            //end of turn while loop
            }

            //reset needed values each round
            printf("\n");
            round++;
            play_pos = sb_pos;
            prev_action = 0;
            call_amount = 0;
            for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
                players[i].raise_amount = 0;
                players[i].called = 0;
            }

            if (round >= 4){
                in_hand = false;
            }
        //end of in_hand while loop
        }

        al_clear_to_color(bgColour);
        display_background(players, font, label_font, player_name, pot_total, sb_pos, call_amount);
        display_bot_hands(players, main_card_array);
        display_hands(players, community, main_card_array, card_back, round);
        display_chips(players, font, player_font);
        display_action(players, label_font);
        al_flip_display();

        //check hand type and get winner
        for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
            players[i].hand_type = check_hand_type(int_card_array, players, community, i);
        }
        int winner = get_winner(players, ties_array, wins_array);

        //distribut pot to winners
        divvy_pot(players, wins_array, ties_array, pot_total);

        //wait three second between hands, but let the player close the display
        float end_time = al_get_time() + 20.0;
        while (true){
            float remaining = end_time - al_get_time();
            if (remaining <= 0){
                break;
            }
            if (al_wait_for_event_timed(event_queue, &ev, remaining)){
                if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
                    end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
                }
                if (ev.type == ALLEGRO_EVENT_KEY_DOWN){
                    if (ev.keyboard.keycode == ALLEGRO_KEY_ENTER){
                        break;
                    }
                }
            }
        }

        //reset values and start the hand
        next_hand(players, community, main_card_array, int_card_array, card_pointer);
        in_hand = true;
        round = 0;
        sb_pos = (sb_pos + 1) % NUMBER_OF_PLAYERS;
        play_pos = (sb_pos + 2) % NUMBER_OF_PLAYERS;
        pot_total = 0;
        call_amount = 0;
        for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
                if (players[i].chips <= 0){
                    players[i].out = true;
                }
                players[i].raise_amount = 0;
            }

        //Check if the player has lost or won the game
        if (players[0].chips <= 0){
            printf("You Lost.");
            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
            return 0;
        }
        else {
            for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
                if (players[i].out == true){
                    loses++;
                }
            }
            if (loses == NUMBER_OF_PLAYERS - 1){
                printf("You Won!");
                end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
                return 0;
            }
            loses = 0;
        }
    }

    end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);
    return 0;
}