#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <omp/EquityCalculator.h>
#include "setup.hpp"

//C++ code CREATED BY COPILOT slightly modified by me to initialize the equity calculator
bool initialize_equity_calc(){
    using namespace omp;
    EquityCalculator calculator;
    const uint64_t board = CardRange::getCardMask("TsJsQsKsAs");
    if (!calculator.start({"2c3c", "random"}, board, 0, true, 0, nullptr, 0.2, 1)){
        printf("Could not start OMPEval self-test\n");
        return false;
    }

    calculator.wait();
    const EquityCalculator::Results results = calculator.getResults();
    if (!results.finished || results.players != 2 || results.hands == 0 ||
        std::abs(results.equity[0] - 0.5) > 1e-12){
        printf("OMPEval self-test returned an unexpected result\n");
        return false;
    }

    return true;
}

//C++ code CREATED BY COPILOT to convert cards stored as integers into the correct data for the equity calculator
uint8_t to_ompeval_card(int card) {
    const uint8_t suit_map[4] = {2, 3, 1, 0}; // clubs, diamonds, hearts, spades
    const int rank = card % 13;
    const int suit = card / 13;
    return static_cast<uint8_t>(rank * 4 + suit_map[suit]);
}

//C++ code created by me and refined by copilot to calculate equity
float calculate_equity(Players player[], Community community, int int_card_array[DECK_SIZE], int player_index, int current_round){
    using namespace omp;
    EquityCalculator calculator;
    uint8_t card1 = to_ompeval_card(int_card_array[player[player_index].card1_index]);
    uint8_t card2 = to_ompeval_card(int_card_array[player[player_index].card2_index]);

    //show the bot the correct ammount of cards
    uint64_t board_mask = 0;
    if (current_round == 1){
        //for loop created by copilot
        for (int i = 0; i < 3; i++){
            if (community.card_index[i] != -1) {
                uint8_t card = to_ompeval_card(int_card_array[community.card_index[i]]);
                board_mask |= (1ULL << card);
            }
        }
    }
    else if (current_round > 1){
        //for loop created by copilot
        for (int i = 0; i < current_round + 2; i++){
            if (community.card_index[i] != -1) {
                uint8_t card = to_ompeval_card(int_card_array[community.card_index[i]]);
                board_mask |= (1ULL << card);
            }
        }
    }

    //created by copilot
    std::vector<std::array<uint8_t, 2>> combos;
    combos.push_back(std::array<uint8_t, 2>{card1, card2});

    if(!calculator.start({CardRange(combos), CardRange("random")}, board_mask, 0, true, 0, nullptr, 0.2, 1)){
        printf("OMPEval calculation returned an unexpected result\n");
        return -1;
    }
    calculator.wait();

    
    EquityCalculator::Results results = calculator.getResults();

    //if statement created by copilot
    if (!results.finished || results.players != 2 || results.hands == 0) {
    printf("OMPEval returned an unexpected result\n");
    return -1;
    }

    return static_cast<float>(results.equity[0]);
}

//0 = call/check 1 == raise 2 == fold
int bot_tree(Players player, int player_index, float equity, int sb_pos){
    if (((5-sb_pos) + player_index) % 5 < (5 - sb_pos)){
        bool in_position = false;
    }
    else{
        bool in_position = true;
    }

}