#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include "setup.hpp"


//function to import the card bitmaps into an array
void import_cards(ALLEGRO_BITMAP* main_card_array[DECK_SIZE], int int_card_array[DECK_SIZE]){

    //create exact names for the files
    const char* ranks[] = {
            "2", "3", "4", "5", "6", "7",
            "8", "9", "10", "jack", "queen", "king", "ace"
        };
    const char* suits[] = {"clubs", "diamonds", "hearts", "spades"};

    //loop through each rank of each suit
    for (int j = 0; j < CARD_RANKS; j++){
        for (int i = 0; i < CARD_SUITS; i++){
            char card[50];

            //create the exact string as the file and load that file into the allegro bitmap array
            snprintf(card, sizeof(card), "cards/%s_of_%s.png", ranks[j], suits[i]);
            int card_index = i * CARD_RANKS + j;
            main_card_array[card_index] = al_load_bitmap(card);
            int_card_array[card_index] = card_index;

            //if a card fails to import, print it in the terminal.
            if (!main_card_array[card_index]){
                printf("Failed to load card image: %s\n", card);
            }
        }
    }
}

//shuffle the deck into a random order
void shuffle_cards(ALLEGRO_BITMAP* deck[DECK_SIZE], int int_deck[DECK_SIZE]){
    //Fisher–Yates shuffle
    for (int i = DECK_SIZE - 1; i > 0; i--){
        int j = rand() % (i + 1);

        ALLEGRO_BITMAP* temp = deck[i];
        int int_temp = int_deck[i];

        int_deck[i] = int_deck[j];
        deck[i] = deck[j];

        int_deck[j] = int_temp;
        deck[j] = temp;
    }
}

//deal cards to the correct ammount of players and take them out of the main deck
void deal_cards(Players player[], Community &community, int deck[DECK_SIZE], int &card_pointer){
    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        player[i].card1_index = card_pointer;
        card_pointer++;
        player[i].card2_index = card_pointer;
        card_pointer++;
        
    }
    for (int i = 0; i < 5; i++){
        community.card_index[i] = card_pointer;
        card_pointer++;
    }
}

//check the hand type of a player given their hand and the community cards
int check_hand_type(int int_card_array[52], Players player[], Community community, int player_index){
    //variables
    int rank_counts[13] = {0};
    int suit_counts[4] = {0};
    bool flush = false;
    bool straight = false;
    int four_of_a_kind = -1;
    int three_of_a_kind = -1;
    int pairs = 0;
    int hand_index_pointer = 0;

    //count the ranks and suits of the cards in the hand
    int rank = int_card_array[player[player_index].card1_index] % 13;
    int suit = int_card_array[player[player_index].card1_index] / 13;
    rank_counts[rank]++;
    suit_counts[suit]++;
    rank = int_card_array[player[player_index].card2_index] % 13;
    suit = int_card_array[player[player_index].card2_index] / 13;
    rank_counts[rank]++;
    suit_counts[suit]++;

    //count the ranks and suits of the cards in the community
    for (int i = 0; i < 5; i++) {
        rank = int_card_array[community.card_index[i]] % 13;
        suit = int_card_array[community.card_index[i]] / 13;
        rank_counts[rank]++;
        suit_counts[suit]++;
    }

    //add quads into the hand_values array
    for (int i = 12; i >= 0; i--){
        if(rank_counts[i] == 4){
            for (int z = 0; z < rank_counts[i]; z++){
                if (hand_index_pointer >= 6 - rank_counts[i]){
                    break;
                }
                player[player_index].hand_values[hand_index_pointer] = i;
                hand_index_pointer++;
            }
        }
    }
    //add trips
    for (int i = 12; i >= 0; i--){
        if(rank_counts[i] == 3){
            for (int z = 0; z < rank_counts[i]; z++){
                if (hand_index_pointer >= 6 - rank_counts[i]){
                    break;
                }
                player[player_index].hand_values[hand_index_pointer] = i;
                hand_index_pointer++;
            }
        }
    }
    //add pairs
    for (int i = 12; i >= 0; i--){
        if(rank_counts[i] == 2){
            for (int z = 0; z < rank_counts[i]; z++){
                if (hand_index_pointer >= 6 - rank_counts[i]){
                    break;
                }
                player[player_index].hand_values[hand_index_pointer] = i;
                hand_index_pointer++;
            }
        }
    }
    
    //add the remaining high cards from high to low 
    for (int i = 12; i >= 0; i--){
        if(hand_index_pointer >= 5){
            break;
        }
        if (rank_counts[i] == 1){
            player[player_index].hand_values[hand_index_pointer] = i;
            hand_index_pointer++;
            }
    }

    //check for flush
    for (int i = 0; i < 4; i++) {
        if (suit_counts[i] >= 5) {
            flush = true;
            for (int j = 12; j >=0; j--){
                if (rank_counts[j] > 0){
                    break;
                }
            }
            break;
        }
    }

    //check for straight
    for (int i = 0; i <= 8; i++) {
        if (rank_counts[i] && rank_counts[i + 1] && rank_counts[i + 2] && rank_counts[i + 3] && rank_counts[i + 4]) {
            straight = true;
            break;
        }
    }

    //check for four of a kind, full house, three of a kind, and pairs
    for (int i = 0; i < 13; i++) {
        if (rank_counts[i] == 4) {
            four_of_a_kind = i;
        } else if (rank_counts[i] == 3) {
            three_of_a_kind = i;
        } else if (rank_counts[i] == 2) {
            pairs++;
        }
    }

    //determine the hand type
    //royal flush and straight flush
    if (flush == true && straight == true){
        if (player[player_index].hand_values[0] == 12){
            player[player_index].hand_type = 9;
            return 9;
        }
        else{
            player[player_index].hand_type = 8;
            return 8; 
        }
    }
    //four of a kind
    if (four_of_a_kind != -1){
        player[player_index].hand_type = 7;
        return 7; 
    }
    //full house
    if (three_of_a_kind != -1 && pairs > 0){
        player[player_index].hand_type = 6;
        return 6; 
    }
    //flush
    if (flush){
        player[player_index].hand_type = 5;
        return 5; 
    }
    //straight
    if (straight){
        player[player_index].hand_type = 4;
        return 4;
    }
    //three of a kind
    if (three_of_a_kind != -1){
        player[player_index].hand_type = 3;
        return 3;
    }
    //two pair
    if (pairs == 2) {
        player[player_index].hand_type = 2;
        return 2;
    }
    //pair
    if (pairs == 1){
        player[player_index].hand_type = 1;
        return 1;
    }
    //high card
    player[player_index].hand_type = 0;
    return 0;
}

//returns >0 if a is better, <0 if worse, 0 if tied
int compare_hands(Players &a, Players &b){
    
    //compare hand types first
    if (a.hand_type != b.hand_type){
        if (a.hand_type > b.hand_type) {return 1;}
        else {return -1;}
    }

    //then check individual card values from highest to lowest
    for (int j = 0; j < 5; j++){
        if (a.hand_values[j] != b.hand_values[j]){
            if (a.hand_values[j] > b.hand_values[j]) {return 1;}
            else {return -1;}
        }
    }
    return 0;
}

//find winner of hand, wins_array is ordered winner first, then everyone else
int get_winner(Players player[], int ties_array[NUMBER_OF_PLAYERS], int wins_array[NUMBER_OF_PLAYERS]){
    int count = 0;
    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        ties_array[i] = 0;
    }

    //insert eligible players in sorted order
    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        if (player[i].folded || player[i].out){
            continue;
        }
        int pos = count;
        while (pos > 0 && compare_hands(player[i], player[wins_array[pos - 1]]) > 0){
            wins_array[pos] = wins_array[pos - 1];
            pos--;
        }
        wins_array[pos] = i;
        count++;
    }

    //everyone else goes last
    int eligible = count;
    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        if (player[i].folded || player[i].out){
            wins_array[count++] = i;
        }
    }

    int winner = wins_array[0];
    int ties = 0;
    for (int i = 1; i < eligible; i++){
        if (compare_hands(player[wins_array[i]], player[winner]) == 0){
            ties++;
        }
    }

    printf("Winning hand type: %d\n", player[winner].hand_type);
    if (ties > 0){
        for (int i = 0; i <= ties; i++){
            ties_array[wins_array[i]] = 1;
        }
        return 0 - (ties + 1);
    }
    return winner;
}

//divvy the pot respectively
void divvy_pot(Players player[], int wins_array[NUMBER_OF_PLAYERS], int ties_array[NUMBER_OF_PLAYERS], int &pot_total){
    
    //find amount of eligible players so that pot divvying works
    int eligible = 0;
    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        if (player[i].folded == false && player[i].out == false){
            eligible++;
        }
    }
    
    //logic for if there were no ties
    bool no_ties = true;
    for (int i = 0; i < eligible; i++){
        if (ties_array[wins_array[i]] == 1){
            no_ties = false;
            break;
        }
    }

    //if there are no ties, divvy the pot among the winners
    if (no_ties){

        //create max side pots
        int pots_array[eligible];
        for (int i = 0; i < eligible; i++){
            if (player[wins_array[i]].folded == false && player[wins_array[i]].out == false){
                pots_array[i] = player[wins_array[i]].total_bet;
            }
        }

        //order pots_array by bet amounts (ascending)
        for (int i = 0; i < eligible - 1; i++){
            if (pots_array[i] > pots_array[i + 1]){
                int temp = pots_array[i];
                pots_array[i] = pots_array[i + 1];
                pots_array[i + 1] = temp;
                i = -1;
            }
        }

        //create pots for each level
        int prev = 0;
        for (int i = 0; i < eligible; i++){
            int count = pots_array[i] - prev;
            if (count <= 0){
                continue;
            }
            int winner = -1;

            for (int j = 0; j < NUMBER_OF_PLAYERS; j++){
                if (player[wins_array[j]].folded == false && player[wins_array[j]].out == false && player[wins_array[j]].total_bet >= count){
                    winner = wins_array[j];
                    break;
                }
            }

            int pot = 0;

            for (int j = 0; j < NUMBER_OF_PLAYERS; j++){
                if (player[j].total_bet >= count){
                    pot += count;
                    player[j].total_bet -= count;
                } 
                else{
                    pot += player[j].total_bet;
                    player[j].total_bet = 0;
                }
            }

            if (winner != -1){
              player[winner].chips += pot;
              pot_total -= pot;
            }
            prev = pots_array[i];
        }
    }

    if (!no_ties){

    }







    //final bit of code to make sure any remaining pot is divvied among eligible players and that all chips are acounted for
    if (pot_total > 0){
        for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
            if (player[i].folded == false && player[i].out == false){
                player[i].chips += pot_total / eligible;
            }
        }
        pot_total = 0;
    }
    int total_chips = 0;
    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        total_chips += player[i].chips;
    }
    if (total_chips != 1000 * NUMBER_OF_PLAYERS){
        player[wins_array[0]].chips += (1000 * NUMBER_OF_PLAYERS) - total_chips;
    }
}   

//start of hand logic
bool start_of_hand(Players players[], int &pot_total, int &call_amount, int &sb_pos, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], Community &community, int int_card_array[DECK_SIZE], int &card_pointer){

    //shuffle and deal cards before each hand
    shuffle_cards(main_card_array, int_card_array);
    deal_cards(players, community, int_card_array, card_pointer);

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
    
    //sb and bb logic
    players[sb_pos].chips -= 1;
    players[sb_pos].called = 1;
    players[sb_pos].raise_amount = 1;
    players[sb_pos].action_played = 2;
    players[sb_pos].raise_amount = 1;
    players[(sb_pos + 1) % NUMBER_OF_PLAYERS].chips -= 2;
    players[(sb_pos + 1) % NUMBER_OF_PLAYERS].called = 2;
    players[(sb_pos + 1) % NUMBER_OF_PLAYERS].raise_amount = 2;
    players[(sb_pos + 1) % NUMBER_OF_PLAYERS].action_played = 2;
    players[(sb_pos + 1) % NUMBER_OF_PLAYERS].raise_amount = 2;

    pot_total += 3;
    call_amount = 2;

    return true;
}

//end of hand logic
bool end_of_hand(Players players[], Community &community, ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT &ev, ALLEGRO_FONT* font, int int_card_array[DECK_SIZE], int &pot_total, int &call_amount, int &sb_pos, int &play_pos, int &loses, bool &in_hand, int &round, int &card_pointer, int ties_array[NUMBER_OF_PLAYERS], int wins_array[NUMBER_OF_PLAYERS]){
    
    //check hand type and get winner
    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        players[i].hand_type = check_hand_type(int_card_array, players, community, i);
    }
    int winner = get_winner(players, ties_array, wins_array);
    
    //distribut pot to winners
    divvy_pot(players, wins_array, ties_array, pot_total);

    //small text to tell the player to press enter to start a new hand: set it to 90
    al_draw_text(font, al_map_rgba_f(1.0f, 1.0f, 1.0f, 0.9f), 1280, 200, ALLEGRO_ALIGN_CENTRE, "Press Enter to start a new hand");

    float end_time = al_get_time() + 20.0;
    while (true){
        float remaining = end_time - al_get_time();
        if (remaining <= 0){
            break;
        }
        if (al_wait_for_event_timed(event_queue, &ev, remaining)){
            if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
                return false;
            }
            if (ev.type == ALLEGRO_EVENT_KEY_DOWN){
                if (ev.keyboard.keycode == ALLEGRO_KEY_ENTER){
                    break;
                }
            }
        }
    }

    //reset values and start the hand
    //set everything back to the default values
    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        for (int j = 0; j < 5; j++){
            players[i].hand_values[j] = -1;
            community.card_index[j] = -1;
        }
        //reset all player.variables
        players[i].hand_type = -1;
        players[i].card1_index = -1;
        players[i].card2_index = -1;
        players[i].action_played = -1;
        players[i].called = 0;
        players[i].raise_amount = 0;
        players[i].total_bet = 0;
        if (players[i].chips >= 0){
            players[i].folded = false;
        }
    }

    card_pointer = 0;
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
        return false;
    }
    else {
        for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
            if (players[i].out == true){
                loses++;
            }
        }
        if (loses == NUMBER_OF_PLAYERS - 1){
            printf("You Won!");
            return false;
        }
        loses = 0;
    }

    //return true to continue the game
    return true;
}

//do the player's turn
bool player_turn(Players players[], Community community, ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], char* player_name, ALLEGRO_BITMAP* card_back, ALLEGRO_FONT* player_font, int round, ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* label_font, ALLEGRO_FONT* font, int &call_amount, int &pot_total, int sb_pos, int &play_pos, int &prev_action, ALLEGRO_SAMPLE* sample){
    
    //make sure player isn't all in
    if (players[play_pos].chips <= 0){
        players[play_pos].action_played = 1;
        return true;
    }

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
            return true;
        }

        //Fold Button
        if (button_pressed(ev, 2340, 1310, 2540, 1420)){
            printf("Fold button pressed\n");
            players[play_pos].action_played = 0;
            players[play_pos].folded = true;
            return true;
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
                return true;
            }
            else{
                printf("Raise button pressed\n");
                players[play_pos].action_played = 3;
                prev_action = players[play_pos].action_played;
                return true;
            }
        }

        //Display Close
        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            return false;
        }

        //Option Button
        if (button_pressed(ev, 2305, 50, 2535, 150)){
            int menu_selection = option_screen(event_queue, ev, font);
            if (menu_selection == 0){
                return false;
            }
            if (menu_selection == 1){
                if (!name_change(event_queue, ev, font, player_name)){
                    return false;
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
    }
}

//do the bot's turn
void bot_turn(Players players[], Community community, int int_card_array[DECK_SIZE], int play_pos, int sb_pos, int &prev_action, int &pot_total, int &call_amount, int round){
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