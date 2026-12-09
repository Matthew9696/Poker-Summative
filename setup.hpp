#pragma once
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>

const int NUMBER_OF_CARDS = 52;
const int CARD_RANKS = 13;
const int CARD_SUITS = 4;
const int DECK_SIZE = CARD_RANKS * CARD_SUITS;
const int SCREEN_W = 2560;
const int SCREEN_H = 1440;
const int NUMBER_OF_PLAYERS = 5;

#define bgColour al_map_rgb(20, 80, 20)

struct Players{
    int card1_index = -1;
    int card2_index = -1;
    int hand_type = -1;
    int chips = 1000;
    int hand_values[7] = {-1, -1, -1, -1, -1, -1, -1};
};

struct Community{
    int card_index[5] = {-1, -1, -1, -1, -1};
};

const char* const hand_types[10] = {
    "High Card",
    "Pair",
    "Two Pair",
    "Three of a Kind",
    "Straight",
    "Flush",
    "Full House",
    "Four of a Kind",
    "Straight Flush",
    "Royal Flush"
};

void import_cards(ALLEGRO_BITMAP* main_card_array[DECK_SIZE], int int_card_array[DECK_SIZE]);
void shuffle_cards(ALLEGRO_BITMAP* deck[DECK_SIZE], int int_deck[DECK_SIZE]);
void deal_cards(Players player[], Community &community, int deck[DECK_SIZE], int &card_pointer);
void end_game(ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* card_back, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_FONT* player_font, ALLEGRO_FONT* font, ALLEGRO_FONT* label_font, bool error);
void display_hands(Players players[], Community community, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_BITMAP* card_back, int round);
void display_background(ALLEGRO_FONT* font, ALLEGRO_FONT* label_font, const char* player_name);
void display_chips(Players players[], ALLEGRO_FONT* font, ALLEGRO_FONT* player_font);
void next_hand(Players player[], Community &community, ALLEGRO_BITMAP *main_card_array[DECK_SIZE], int int_card_array[DECK_SIZE], int &card_pointer);
int title_screen(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font);
int check_hand_type(int temp_card_array[52], Players player[], Community community, int player_index);
int option_screen(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font);
int compare_hands(Players player[]);
float calculate_equity(Players player[], Community community, int int_card_array[DECK_SIZE], int player_index, int current_round);
bool initialize_equity_calc();
bool name_change(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font, char player_name[256]);
bool initialize_allegro(ALLEGRO_DISPLAY*& display);
bool button_pressed(ALLEGRO_EVENT event, int button_x, int button_y, int button_x2, int button_y2);
bool get_raise_amount(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font,ALLEGRO_FONT* label_font, int max_amount, int &raise_amount, int &pot_total);
void raise(Players player[], int raise_amount);