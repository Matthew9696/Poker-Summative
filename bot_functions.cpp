#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <omp/EquityCalculator.h>
#include "setup.hpp"
#include <cmath>
#include <cstdio>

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
uint8_t to_ompeval_card(int app_card) {
    const uint8_t suit_map[4] = {2, 3, 1, 0}; // clubs, diamonds, hearts, spades
    const int rank = app_card % 13;
    const int suit = app_card / 13;
    return static_cast<uint8_t>(rank * 4 + suit_map[suit]);
}

int calculate_equity(Players player[], Community community, int player_index){
    using namespace omp;
    EquityCalculator calculator;
}