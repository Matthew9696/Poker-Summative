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
int calculate_equity(Players player[], Community community, int int_card_array[DECK_SIZE], int player_index, int current_round){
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

    return static_cast<int>(results.equity[0] * 100);
}

//decision tree for bot actions based on position and equity
//prev_action values: 0 == check, 1 == call, 2 == bet, 3 == all-in
//return values: 0 == fold, 1 == check, 2 == call, 3 == raise / all-in, -1 == error
int do_bot_action(Players player[], int player_index, int equity, int sb_pos, int prev_action, int &pot_total, int &call_amount, int round){
    //define position variabels
    bool early_pos = false;
    bool mid_pos = false;
    bool late_pos = false;

    //check if no chips left
    if (player[player_index].chips == 0){
        return 1;
    }

    //don't let the bot continuously raise
    if (player[player_index].action_played > 2){
        int to_call = call_amount - player[player_index].raise_amount;
        if (to_call > player[player_index].chips){
            to_call = player[player_index].chips;
        }
        player[player_index].chips -= to_call;
        pot_total += to_call;
        player[player_index].raise_amount += to_call;
        return 2;
    }

    //add  a small rng tree to main decision tree to vary decision
    //add a small chance for a large variation
    if (rand() % 20 == 0){
        equity += rand() % 51 - 25;
    }
    //add a higher chance for a medium variation
    else if (rand() % 10 == 0){
        equity += rand() % 21 - 10;
    }
    //always add a small variation
    equity += rand() % 11 - 5;

    //minimum equity needed to call, based on pot odds; scaled down so bots call looser than exact pot odds (much looser preflop)
    int amount_to_call = call_amount - player[player_index].raise_amount;
    if (amount_to_call > player[player_index].chips){
        amount_to_call = player[player_index].chips;
    }
    int call_threshold = 0;
    if (amount_to_call > 0){
        call_threshold = (amount_to_call * 100) / (pot_total + amount_to_call);
        call_threshold = round == 0 ? call_threshold / 2 : (call_threshold * 4) / 5;
    }

    //calculate bot position
    if (player_index >= sb_pos && player_index < sb_pos + 2){
        early_pos = true;
    }
    else if (player_index >= sb_pos + 2 && player_index < sb_pos + 4){
        mid_pos = true;
    }
    else{
        late_pos = true;
    }

    //early position tree (values can be changed for easier or harder bots)
    if(early_pos){
        if(equity > 90){
            int result = 2;
            if (call_amount < player[player_index].chips + player[player_index].raise_amount){
                call_amount = player[player_index].chips + player[player_index].raise_amount;
                result = 3;
            }
            pot_total += player[player_index].chips;
            player[player_index].raise_amount += player[player_index].chips;
            player[player_index].called += player[player_index].chips;
            player[player_index].chips = 0;
            return result;
        }
        else if(equity > 60){
            int raise_size = get_bot_raise(player, player_index, sb_pos, prev_action, equity, pot_total);
            int result = 2;
            if (raise_size > call_amount){
                call_amount += raise_size;
                result = 3;
            }
            int to_call = call_amount - player[player_index].raise_amount;
            if (to_call > player[player_index].chips){
                to_call = player[player_index].chips;
            }
            player[player_index].chips -= to_call;
            pot_total += to_call;
            player[player_index].raise_amount += to_call;
            player[player_index].called += to_call;
            return result;
        }

        if (equity > call_threshold + 5 && call_amount > 0){
            int to_call = call_amount - player[player_index].raise_amount;
            if (to_call > player[player_index].chips){
                to_call = player[player_index].chips;
            }
            player[player_index].chips -= to_call;
            pot_total += to_call;
            player[player_index].raise_amount += to_call;
            player[player_index].called += to_call;
            return 2;
        }
        else if (call_amount == 0){
            return 1;
        }
        else{

            if (sb_pos == player_index && call_amount == 2){
                return 1; //check option for small blind with no call amount
            }

            player[player_index].folded = true;
            return 0;
        }
    }
    //mid position tree (values can be changed for easier or harder bots)
    if(mid_pos){
        if(equity > 85){
            int result = 2;
            if (call_amount < player[player_index].chips + player[player_index].raise_amount){
                call_amount = player[player_index].chips + player[player_index].raise_amount;
                result = 3;
            }
            pot_total += player[player_index].chips;
            player[player_index].called += player[player_index].chips;
            player[player_index].raise_amount += player[player_index].chips;
            player[player_index].chips = 0;
            return result;
        }
        else if(equity > 55){
            int raise_size = get_bot_raise(player, player_index, sb_pos, prev_action, equity, pot_total);
            int result = 2;
            if (raise_size > call_amount){
                call_amount += raise_size;
                result = 3;
            }
            int to_call = call_amount - player[player_index].raise_amount;
            if (to_call > player[player_index].chips){
                to_call = player[player_index].chips;
            }
            player[player_index].chips -= to_call;
            pot_total += to_call;
            player[player_index].raise_amount += to_call;
            player[player_index].called += to_call;
            return result;
        }

        if (equity > call_threshold && call_amount > 0){
            int to_call = call_amount - player[player_index].raise_amount;
            if (to_call > player[player_index].chips){
                to_call = player[player_index].chips;
            }
            player[player_index].chips -= to_call;
            pot_total += to_call;
            player[player_index].called += to_call;
            player[player_index].raise_amount += to_call;
            return 2;
        }
        else if (call_amount == 0){
            return 1;
        }
        else{

            if (sb_pos == player_index && call_amount == 2){
                return 1; //check option for small blind with no call amount
            }

            player[player_index].folded = true;
            return 0;
        }

    }

    //late position tree (values can be changed for easier or harder bots)
    if(late_pos){
        if(equity > 80){
            int result = 2;
            if (call_amount < player[player_index].chips + player[player_index].raise_amount){
                call_amount = player[player_index].chips + player[player_index].raise_amount;
                result = 3;
            }
            pot_total += player[player_index].chips;
            player[player_index].raise_amount += player[player_index].chips;
            player[player_index].called += player[player_index].chips;
            player[player_index].chips = 0;
            return result;
        }
        else if(equity > 50){
            int raise_size = get_bot_raise(player, player_index, sb_pos, prev_action, equity, pot_total);
            int result = 2;
            if (raise_size > call_amount){
                call_amount += raise_size;
                result = 3;
            }
            int to_call = call_amount - player[player_index].raise_amount;
            if (to_call > player[player_index].chips){
                to_call = player[player_index].chips;
            }
            player[player_index].chips -= to_call;
            pot_total += to_call;
            player[player_index].called += to_call;
            player[player_index].raise_amount += to_call;
            return result;
        }

        if (equity > call_threshold - 5 && call_amount > 0){
            int to_call = call_amount - player[player_index].raise_amount;
            if (to_call > player[player_index].chips){
                to_call = player[player_index].chips;
            }
            player[player_index].chips -= to_call;
            pot_total += to_call;
            player[player_index].raise_amount += to_call;
            player[player_index].called += to_call;
            return 2;
        }
        else if (call_amount == 0){
            return 1;
        }
        else{
            if (sb_pos == player_index && call_amount == 2){
                return 1;
            }
            
            player[player_index].folded = true;
            return 0;
        }
    }
    
    //logiiiiic

    //return -1 in case of error
    return -1;
}

//calculate the bot's raise amount
int get_bot_raise(Players player[], int player_index, int sb_pos, int prev_action, int equity, int &pot_total){
    int raise_size = 0;
    if (prev_action <= 2){
        //add some more randomness so the bots aren't too predictable
        raise_size = equity + (rand() % 51) - 25;
        if (raise_size > player[player_index].chips){
            raise_size = player[player_index].chips;
        }
    }
    return raise_size;
}