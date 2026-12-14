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
static int compare_hands(const Players &a, const Players &b){
    if (a.hand_type != b.hand_type){
        return a.hand_type > b.hand_type ? 1 : -1;
    }
    for (int j = 0; j < 5; j++){
        if (a.hand_values[j] != b.hand_values[j]){
            return a.hand_values[j] > b.hand_values[j] ? 1 : -1;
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

//reset needed values
void next_hand(Players player[], Community &community, ALLEGRO_BITMAP *main_card_array[DECK_SIZE], int int_card_array[DECK_SIZE], int &card_pointer){
    //set everything back to the default values
    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        for (int j = 0; j < 5; j++){
            player[i].hand_values[j] = -1;
            community.card_index[j] = -1;
        }
        //reset all player.variables
        player[i].hand_type = -1;
        player[i].card1_index = -1;
        player[i].card2_index = -1;
        player[i].action_played = -1;
        player[i].called = 0;
        player[i].raise_amount = 0;
        if (player[i].chips >= 0){
            player[i].folded = false;
        }
    }

    //reset card_pointer, shuffle the deck, and deal cards once all players are reset
    card_pointer = 0;
    shuffle_cards(main_card_array, int_card_array);
    deal_cards(player, community, int_card_array, card_pointer);
}

//divvy the pot respectively
void divvy_pot(Players player[], int wins_array[NUMBER_OF_PLAYERS], int ties_array[NUMBER_OF_PLAYERS], int &pot_total){

}