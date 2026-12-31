/*
Matthew Goddard and Adam Eldery - Ontario Hold'em

Music from https://5226399-ost-grand-theft-auto-v.mp3.pm/song/88717331-welcome-to-los-santos/
Equity bot folder from: https://github.com/zekyll/OMPEval
Card images from: https://code.google.com/archive/p/vector-playing-cards/downloads
*/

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
    srand(time(NULL));

    //initialize variables
    ALLEGRO_DISPLAY* display = nullptr;
    ALLEGRO_FONT* font = nullptr;
    ALLEGRO_FONT* label_font = nullptr;
    ALLEGRO_FONT* player_font = nullptr;
    ALLEGRO_SAMPLE *sample=  nullptr;
    ALLEGRO_BITMAP* card_back = nullptr;
    ALLEGRO_EVENT_QUEUE *event_queue = nullptr;
    ALLEGRO_BITMAP* main_card_array[DECK_SIZE] = {};
    ALLEGRO_EVENT ev;
    Players players[NUMBER_OF_PLAYERS] = {};
    Community community;
    int card_pointer = 0;
    int round = 0;
    int int_card_array[DECK_SIZE] = {};
    int sb_pos = rand() % NUMBER_OF_PLAYERS;
    int play_pos = (sb_pos + 2) % NUMBER_OF_PLAYERS;
    int prev_action = 0;
    int loses = 0;
    int folds = 0;
    int call_amount = 0;
    int ties_array[NUMBER_OF_PLAYERS] = {};
    int wins_array[NUMBER_OF_PLAYERS] = {};
    char player_name[256] = "Player";
    bool running = true;
    bool in_hand = true;
    //setup function to import everything and get ready for play
    if (!initialize(display, event_queue, main_card_array, card_back, font, label_font, player_font, sample, players, int_card_array)){
        return -1;
    }

    //title screen while loop
    int option_selected = -1;
    while (option_selected != 1){
        option_selected = title_screen(players, event_queue, ev, font, player_name);
        //if they exit the game
        if (option_selected == 0){
            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false, players, int_card_array, community, ties_array, wins_array);
        }
        if (option_selected == 2){
            start_of_hand(players, call_amount, sb_pos, main_card_array, community, int_card_array, card_pointer, loses);
            end_of_hand(players, community, event_queue, ev, int_card_array, call_amount, sb_pos, play_pos, in_hand, round, card_pointer, ties_array, wins_array, font, player_name);
            for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
                players[i].chips = 1000;
            }
        }
    }

    /*****************************END OF SETUP******************************/

    /*****************************START OF RUNNING LOOP*******************************/

    while (running){

        //per hand setup
        if (!start_of_hand(players, call_amount, sb_pos, main_card_array, community, int_card_array, card_pointer, loses)){
            if (players[0].chips <= 0 && lose_screen(event_queue, ev, font)){
                // Reset every player's bankroll and clear the completed hand before restarting.
                for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
                    players[i].chips = 1000;
                    players[i].card1_index = -1;
                    players[i].card2_index = -1;
                    players[i].hand_type = -1;
                    players[i].action_played = -1;
                    players[i].last_action_amount = 0;
                    players[i].raise_amount = 0;
                    players[i].total_bet = 0;
                    players[i].folded = false;
                    players[i].out = false;
                    for (int j = 0; j < 5; j++){
                        players[i].hand_values[j] = -1;
                    }
                }
                for (int i = 0; i < 5; i++){
                    community.card_index[i] = -1;
                }
                community.total_pot = 0;
                for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
                    community.side_pots[i] = 0;
                    ties_array[i] = 0;
                    wins_array[i] = 0;
                }

                card_pointer = 0;
                round = 0;
                prev_action = 0;
                call_amount = 0;
                loses = 0;
                folds = 0;
                sb_pos = rand() % NUMBER_OF_PLAYERS;
                play_pos = (sb_pos + 2) % NUMBER_OF_PLAYERS;
                in_hand = true;
                continue;
            }
            // The player did not choose to restart, or the game ended for another reason.
            running = false;
            break;
        }

        while(in_hand){
            if (round > 0){
                for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
                    players[i].action_played = -1;
                    players[i].last_action_amount = 0;
                }
            }

            //start at utg if preflop, else start at sb and do bot actions for each bot until the player, then wait for the player's action, then continue with the rest of the bots.
            int turn = 0;
            while (turn < NUMBER_OF_PLAYERS){

                //first frame of round
                display_all(players, community, main_card_array, card_back, font, label_font, player_font, player_name, sb_pos, call_amount, round);
                al_flip_display();

                //if it's the player's turn, let him play his action
                if (play_pos == 0 && players[play_pos].folded == false){
                    if (!player_turn(players, community, display, main_card_array, player_name, card_back, player_font, round, event_queue, ev, label_font, font, call_amount, sb_pos, play_pos, prev_action, sample, int_card_array, ties_array, wins_array, card_pointer, in_hand, loses)){
                        running = false;
                        break;
                    }
                }

                //play bot action if it's not the player's turn
                else if (play_pos != 0){
                    bot_turn(players, community, int_card_array, play_pos, sb_pos, prev_action, call_amount, round);
                }

                //only wait if the player hasn't folded
                if (players[(play_pos + 1) % NUMBER_OF_PLAYERS].folded == false && players[(play_pos + 1) % NUMBER_OF_PLAYERS].out == false){
                    if (!custom_wait(event_queue, ev, 1.0, false, players, font, player_name)){
                        in_hand = false;
                        running = false;
                        break;
                    }
                }

                //always let the player close the display if they have folded
                else if (players[0].folded){
                    while (al_get_next_event(event_queue, &ev)){
                        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
                            running = false;
                            break;
                        }
                    }
                }

                //if someone raised, reset the turn counter
                if (!players[play_pos].folded && players[play_pos].action_played > 2){
                    turn = 0;
                }

                display_all(players, community, main_card_array, card_back, font, label_font, player_font, player_name, sb_pos, call_amount, round);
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
            if (running == false){
                break;
            }
            round++;
            play_pos = sb_pos;
            prev_action = 0;
            call_amount = 0;
            for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
                players[i].total_bet += players[i].raise_amount;
                players[i].raise_amount = 0;
            }

            if (round >= 4){
                in_hand = false;
            }
            
        //end of in_hand while loop
        }

        if (!running){
            break;
        }

        for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
            players[i].hand_type = check_hand_type(int_card_array, players, community, i);
        }
        int winner = get_winner(players, ties_array, wins_array);

        //manually display everything so that you can see bot hands
        display_all(players, community, main_card_array, card_back, font, label_font, player_font, player_name, sb_pos, call_amount, round);
        display_bot_hands(players, main_card_array);
        display_winner(winner, player_name, font);

        //small text to tell the player to press enter to start a new hand: set it to 90
        al_draw_text(font, al_map_rgba_f(1.0f, 1.0f, 1.0f, 0.9f), 1280, 135, ALLEGRO_ALIGN_CENTRE, "Press Enter to start a new hand");

        al_flip_display();

        //handle end of hand logic
        if (!end_of_hand(players, community, event_queue, ev, int_card_array, call_amount, sb_pos, play_pos, in_hand, round, card_pointer, ties_array, wins_array, font, player_name)){
            running = false;
            break;
        }
    }

    end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false, players, int_card_array, community, ties_array, wins_array);
    return 0;
}