#pragma once
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>

const int NUMBER_OF_CARDS = 52;
const int CARD_RANKS = 13;
const int CARD_SUITS = 4;
const int DECK_SIZE = CARD_RANKS * CARD_SUITS;
const int SCREEN_W = 2560;
const int SCREEN_H = 1440;
const int NUMBER_OF_HAND_TYPES = 10;
const int NUMBER_OF_PLAYERS = 5;

#define bgColour al_map_rgb(20, 80, 20)

struct Players{
    int card1_index;
    int card2_index;
    char hand_type[20];
};

struct Community{
    int card_index[5];
    char hand_type[20];
};

const char* const handTypes[NUMBER_OF_HAND_TYPES] = {
    "High Card", "Pair", "Two Pair", "Three of a Kind", "Straight" , "Flush", "Full House"
    ,"Four of a Kind", "Straight Flush", "Royal Flush"
};

void import_cards(ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_BITMAP* calc_card_array[CARD_SUITS][CARD_RANKS]);
void shuffle_cards(ALLEGRO_BITMAP* deck[DECK_SIZE], int int_deck[DECK_SIZE]);
void deal_cards(Players player[], Community &community, int deck[DECK_SIZE], int &card_pointer);
void end_game(ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* card_back, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_BITMAP* calc_card_array[CARD_SUITS][CARD_RANKS], ALLEGRO_EVENT_QUEUE *event_queue, bool error);
void display_hands(Players players[], Community community, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_BITMAP* card_back, int round);
int title_screen(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font);
bool initialize_allegro(ALLEGRO_DISPLAY*& display);
bool button_pressed(ALLEGRO_EVENT event, int button_x, int button_y, int button_x2, int button_y2);
void display_background(void);

