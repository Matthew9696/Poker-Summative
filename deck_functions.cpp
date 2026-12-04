//function to import the card bitmaps into an array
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


//function to import the card bitmaps into an array
void import_cards(ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_BITMAP* calc_card_array[CARD_SUITS][CARD_RANKS]){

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
            int card_index = j * CARD_SUITS + i;
            main_card_array[card_index] = al_load_bitmap(card);
            calc_card_array[i][j] = al_load_bitmap(card);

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
        player[i].card1_index = deck[card_pointer++];
        player[i].card2_index = deck[card_pointer++];
    }
    for (int i = 0; i < 5; i++){
        community.card_index[i] = deck[card_pointer];
        card_pointer++;
    }
}

//check the hand type of a player given their hand and the community cards
int check_hand_type(int temp_card_array[52], Players player[], Community community, int player_index){
    //variables
    int rank_counts[13] = {0};
    int suit_counts[4] = {0};
    bool flush = false; 
    int flush_suit = -1;
    bool straight = false;
    int straight_high_card = -1;
    int four_of_a_kind = -1;
    int full_house = -1;
    int three_of_a_kind = -1;
    int pairs = 0;

    //count the ranks and suits of the cards in the hand
    for (int i = 0; i < 7; i++) {
        int rank = temp_card_array[i] % 13;
        int suit = temp_card_array[i] / 13;
        rank_counts[rank]++;
        suit_counts[suit]++;
    }

    //check for flush
    for (int i = 0; i < 4; i++) {
        if (suit_counts[i] >= 5) {
            flush = true;
            flush_suit = i;
            break;
        }
    }

    //check for straight
    for (int i = 0; i <= 8; i++) {
        if (rank_counts[i] && rank_counts[i + 1] && rank_counts[i + 2] && rank_counts[i + 3] && rank_counts[i + 4]) {
            straight = true;
            straight_high_card = i + 4;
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
    if (flush == true && straight == true){
        if (straight_high_card == 12){
            return 9; //royal flush
        }
        else{
            return 8; //straight flush
        }
    }
    if (four_of_a_kind != -1) {
        return 7; // four of a kind
    }
    if (three_of_a_kind != -1 && pairs > 0) {
        return 6; // full house
    }
    if (flush) {
        return 5; // flush
    }
    if (straight) {
        return 4; // straight
    }
    if (three_of_a_kind != -1) {
        return 3; // three of a kind
    }
    if (pairs == 2) {
        return 2; // two pair
    }
    if (pairs == 1) {
        return 1; // pair
    }
    return 0; // high card
}