#pragma once
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_audio.h>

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
    int chips = 0;
    int hand_values[5] = {-1, -1, -1, -1, -1};
    int action_played = -1;
    int last_action_amount = 0;
    int raise_amount = 0;
    int total_bet = 0;
    bool folded = false;
    bool out = false;
};

struct Community{
    int card_index[5] = {-1, -1, -1, -1, -1};
    int total_pot = 0;
    int side_pots[NUMBER_OF_PLAYERS] = {0};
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
void add_to_pot(Players players[], Community &community, int play_pos, int &call_amount);
void end_game(ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* card_back, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_FONT* player_font, ALLEGRO_FONT* font, ALLEGRO_FONT* label_font, ALLEGRO_SAMPLE* sample, bool error, Players players[], int int_card_array[DECK_SIZE], Community community, int ties_array[NUMBER_OF_PLAYERS], int wins_array[NUMBER_OF_PLAYERS]);
void display_hands(Players players[], Community community, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_BITMAP* card_back, int round);
void display_background(Players player[], ALLEGRO_FONT* font, ALLEGRO_FONT* label_font, const char* player_name, const Community &community, int sb_pos, int call_amount);
void display_chips(Players players[], ALLEGRO_FONT* font, ALLEGRO_FONT* player_font);
void display_bot_hands(Players players[], ALLEGRO_BITMAP *main_card_array[]);
void display_action(Players player[], ALLEGRO_FONT *Label_font);
void display_winner(int winner, const char *player_name, ALLEGRO_FONT *font);
void divvy_pot(Players player[], int wins_array[NUMBER_OF_PLAYERS], int ties_array[NUMBER_OF_PLAYERS], Community &community);
void bot_turn(Players players[], Community &community, int int_card_array[DECK_SIZE], int play_pos, int sb_pos, int &prev_action, int &call_amount, int round);
void display_all(Players players[], Community community, ALLEGRO_BITMAP *main_card_array[], ALLEGRO_BITMAP *card_back, ALLEGRO_FONT *font, ALLEGRO_FONT *label_font, ALLEGRO_FONT *player_font, const char *player_name, int sb_pos, int call_amount, int round);
bool end_of_hand(Players players[], Community &community, ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT &ev, int int_card_array[DECK_SIZE], int &call_amount, int &sb_pos, int &play_pos, bool &in_hand, int &round, int &card_pointer, int ties_array[NUMBER_OF_PLAYERS], int wins_array[NUMBER_OF_PLAYERS], ALLEGRO_FONT* font, char player_name[256]);
bool initialize_equity_calc();
bool custom_wait(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT &ev, float wait_time, bool skipable, Players players[], ALLEGRO_FONT* font, char player_name[256]);
bool name_change(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font, char player_name[256]);
bool initialize(ALLEGRO_DISPLAY*& display, ALLEGRO_EVENT_QUEUE*& event_queue, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_BITMAP*& card_back, ALLEGRO_FONT*& font, ALLEGRO_FONT *&label_font, ALLEGRO_FONT *&player_font, ALLEGRO_SAMPLE *&sample, Players players[], int int_card_array[DECK_SIZE]);
bool button_pressed(ALLEGRO_EVENT event, int button_x, int button_y, int button_x2, int button_y2);
bool lose_screen(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT &ev, ALLEGRO_FONT* font);
bool get_raise_amount(Players players[], Community &community, ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], char* player_name, ALLEGRO_BITMAP* card_back, ALLEGRO_FONT* player_font, int round, ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* label_font, ALLEGRO_FONT* font, int max_amount, int &call_amount, int sb_pos, ALLEGRO_SAMPLE* sample, int int_card_array[DECK_SIZE], int ties_array[NUMBER_OF_PLAYERS], int wins_array[NUMBER_OF_PLAYERS]);
bool start_of_hand(Players players[], int &call_amount, int &sb_pos, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], Community &community, int int_card_array[DECK_SIZE], int &card_pointer, int &loses);
bool player_turn(Players players[], Community &community, ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], char* player_name, ALLEGRO_BITMAP* card_back, ALLEGRO_FONT* player_font, int round, ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* label_font, ALLEGRO_FONT* font, int &call_amount, int sb_pos, int &play_pos, int &prev_action, ALLEGRO_SAMPLE* sample, int int_card_array[DECK_SIZE], int ties_array[NUMBER_OF_PLAYERS], int wins_array[NUMBER_OF_PLAYERS], int &card_pointer, bool &in_hand, int &loses);
int title_screen(Players players[], ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font, char *player_name);
int check_hand_type(int int_card_array[52], Players player[], Community community, int player_index);
int option_screen(Players players[], ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font);
int get_winner(Players player[], int ties_array[NUMBER_OF_PLAYERS], int wins_array[NUMBER_OF_PLAYERS]);
int do_bot_action(Players player[], int player_index, int equity, int sb_pos, int prev_action, Community &community, int &call_amount, int round);
int calculate_equity(Players player[], Community community, int int_card_array[DECK_SIZE], int player_index, int current_round);
int get_bot_raise(Players player[], int player_index, int sb_pos, int prev_action, int equity);
int compare_hands(Players &a, Players &b);