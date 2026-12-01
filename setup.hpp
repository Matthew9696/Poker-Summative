#pragma once
#include <allegro5/allegro.h>

const int NUMBER_OF_CARDS = 52;
const int CARD_RANKS = 13;
const int CARD_SUITS = 4;
const int DECK_SIZE = CARD_RANKS * CARD_SUITS;
const int SCREEN_W = 2560;
const int SCREEN_H = 1440;
const int NUMBER_OF_HAND_TYPES = 10;
const int NUMBER_OF_PLAYERS = 6;

#define bgColour al_map_rgb(20, 80, 20)

struct Players{
    int rank;
    int suit;
};

// replaces the handTypes macro
const char* const handTypes[NUMBER_OF_HAND_TYPES] = {
    "High Card", "Pair", "Two Pair", "Three of a Kind", "Straight" , "Flush", "Full House"
    ,"Four of a Kind", "Straight Flush", "Royal Flush"
};

void import_cards(ALLEGRO_BITMAP* main_card_array[DECK_SIZE]);
void shuffle_cards(ALLEGRO_BITMAP* deck[DECK_SIZE]);
int title_screen(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev);
bool initialize_allegro(ALLEGRO_DISPLAY*& display);
bool button_pressed(ALLEGRO_EVENT event, int button_x, int button_y, int button_x2, int button_y2);