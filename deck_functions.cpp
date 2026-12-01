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
void import_cards(ALLEGRO_BITMAP* main_card_array[DECK_SIZE]){

    //create exact names for the files
    const char* ranks[] = {
            "2", "3", "4", "5", "6", "7",
            "8", "9", "10", "jack", "queen", "king", "ace"
        };
    const char* suits[] = {"clubs", "diamonds", "hearts", "spades"};

    //loop through each rank of each suit
    for (int i = 0; i < CARD_SUITS; i++){
        for (int j = 0; j < CARD_RANKS; j++){
            char card[50];

            //create the exact string as the file and load that file into the allegro bitmap array
            snprintf(card, sizeof(card), "cards/%s_of_%s.png", ranks[j], suits[i]);
            main_card_array[(j+1) * (i+1) - 1] = al_load_bitmap(card);

            //if a card fails to import, print it in the terminal.
            if (!main_card_array[(j+1) * (i+1) - 1]) {
                printf("Failed to load card image: %s\n", card);
            }
        }
    }
}

//shuffle the deck into a random order
void shuffle_cards(ALLEGRO_BITMAP* deck[DECK_SIZE]){
    //Fisher–Yates shuffle
    for (int i = DECK_SIZE - 1; i > 0; i--){
        int j = rand() % (i + 1);
        ALLEGRO_BITMAP* temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

//deal cards to the correct ammount of players and take them out of the main deck
void deal_cards(Players player[], ALLEGRO_BITMAP* deck[DECK_SIZE]){
    int cards = NUMBER_OF_PLAYERS * 2;
    for (int i = 0; i < cards; i++){
    }
}