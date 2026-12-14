#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include "setup.hpp"

//function to initialize allegro and create a display
bool initialize_allegro(ALLEGRO_DISPLAY*& display){

	// Initialize Allegro and check everything
    if (!al_init()) {
        printf("Failed to initialize Allegro.\n");
        return false;
    }

    if (!al_init_image_addon()) {
        printf("Failed to initialize Allegro image addon.\n");
        return false;
    }

    display = al_create_display(SCREEN_W, SCREEN_H);
    if (!display) {
        printf("Failed to create display.\n");
        return false;
    }

    //set window title
    al_set_window_title(display, "Summative Project: Poker");

    //install allegro addons for mouse and keyboard input
    al_install_mouse();
    al_install_keyboard();

    //audio must be installed, codecs initialized, and a sample slot reserved before loading/playing
    if (!al_install_audio()) {
        printf("Failed to install audio.\n");
        return false;
    }
    if (!al_init_acodec_addon()) {
        printf("Failed to initialize audio codecs.\n");
        return false;
    }
    if (!al_reserve_samples(1)) {
        printf("Failed to reserve audio samples.\n");
        return false;
    }

    //successfull initialization
    return true;
}

//function to check if a button was clicked
bool button_pressed(ALLEGRO_EVENT event, int button_x, int button_y, int button_x2, int button_y2) {
    //check event type
    if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_UP) {
        int mouse_x = event.mouse.x;
        int mouse_y = event.mouse.y;

        //check to see if the mouse is inside the boundaries of the button
        if (mouse_x >= button_x && mouse_x <= button_x2 && mouse_y >= button_y && mouse_y <= button_y2) {
            return true;
        }
    }
    return false;
}

//start the game on the main screen
int title_screen(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font){
    
    //set screen and create the start buttons
    al_clear_to_color(bgColour);

    //Start button
    al_draw_filled_rounded_rectangle(1080, 400, 1480, 580, 30, 30, al_map_rgb(0,0,128));
    al_draw_text(font, al_map_rgb(255, 255, 255), 1280, 450, ALLEGRO_ALIGN_CENTRE, "Start Game");

    //Options button
    al_draw_filled_rounded_rectangle(1080, 640, 1480, 820, 30, 30, al_map_rgb(0,0,128));
    al_draw_text(font, al_map_rgb(255, 255, 255), 1280, 690, ALLEGRO_ALIGN_CENTRE, "Options");
    al_flip_display();

    //check to see if the button is pressed or if the display is closed
    while (true){
        al_wait_for_event(event_queue, &ev);
        //Start button pressed
        if (button_pressed(ev, 1080, 400, 1480, 580)){
            return 1;
        }
        //Options button pressed
        else if(button_pressed(ev, 1080, 640, 1480, 820)){
            return 2;
        }
        else if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            return 0;
        }
    }
}

int option_screen(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font){
    
    //set screen and create the start buttons
    al_clear_to_color(bgColour);

    al_draw_filled_rounded_rectangle(1080, 400, 1480, 580, 30, 30, al_map_rgb(0,0,128));
    al_draw_text(font, al_map_rgb(255, 255, 255), 1280, 450, ALLEGRO_ALIGN_CENTRE, "Change Name");
    al_draw_filled_rounded_rectangle(1080, 640, 1480, 820, 30, 30, al_map_rgb(0,0,128));
    al_draw_text(font, al_map_rgb(255, 255, 255), 1280, 690, ALLEGRO_ALIGN_CENTRE, "Option 2");
    al_flip_display();

    //check to see if the button is pressed or if the display is closed
    while (true){
        al_wait_for_event(event_queue, &ev);
        if (button_pressed(ev, 1080, 400, 1480, 580)){
            return 1;
        }
        else if(button_pressed(ev, 1080, 640, 1480, 820)){
            return 2;
        }
        else if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            return 0;
        }
    }
}

//function that ends the code
void end_game(ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* card_back, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_FONT* player_font, ALLEGRO_FONT* font, ALLEGRO_FONT* label_font, ALLEGRO_SAMPLE* sample, bool error){
    
    //destroy all bitmaps, display, and event queue
    for(int i = 0; i < DECK_SIZE; i++){
        if (main_card_array[i]){
            al_destroy_bitmap(main_card_array[i]);
        }
    }
    al_destroy_bitmap(card_back);
    al_destroy_display(display);
    al_destroy_event_queue(event_queue);
    al_destroy_font(player_font);
    al_destroy_font(font);
    al_destroy_font(label_font);
    al_destroy_sample(sample);
    al_stop_samples();

    //if there was an error, exit with an error code, otherwise exit normally
    if(error){exit(1);}
    else{exit(0);}
}

//show hands on screen
void display_hands(Players players[], Community community, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_BITMAP* card_back, int round){

    //only display hands if they haven't folded
    if (players[0].out == false && players[0].folded == false){
    //Player's hand
    al_draw_scaled_rotated_bitmap(main_card_array[players[0].card1_index], 81.5f, 243.0f, 1255.0f, 1300.0f, 1.0f, 1.0f, -0.096f, 0);
    al_draw_scaled_rotated_bitmap(main_card_array[players[0].card2_index], 81.5f, 243.0f, 1305.0f, 1300.0f, 1.0f, 1.0f, 0.096f, 0);
    }

    if (round < 4){
        //bots' hands
        if (players[1].out == false && players[1].folded == false){
        //bot 1
        al_draw_scaled_rotated_bitmap(card_back, 163.0f, 243.0f, 400.0+(163/3.0f), 1000.0f, 0.8f, 0.8f, -0.096f, 0);
        al_draw_scaled_rotated_bitmap(card_back, 0.0f, 243.0f, 400.0-(163/3.0f), 1000.0f, 0.8f, 0.8f, 0.096f, 0);
        }

        if (players[2].out == false && players[2].folded == false){
        //bot 2
        al_draw_scaled_rotated_bitmap(card_back, 163.0f, 243.0f, 560.0+(163/3.0f), 400.0f, 0.8f, 0.8f, -0.096f, 0);
        al_draw_scaled_rotated_bitmap(card_back, 0.0f, 243.0f, 560.0-(163/3.0f), 400.0f, 0.8f, 0.8f, 0.096f, 0);
        }

        if (players[3].out == false && players[3].folded == false){
        //bot 3
        al_draw_scaled_rotated_bitmap(card_back, 163.0f, 243.0f, 1848.0+(163/3.0f), 400.0f, 0.8f, 0.8f, -0.096f, 0);
        al_draw_scaled_rotated_bitmap(card_back, 0.0f, 243.0f, 1848.0-(163/3.0f), 400.0f, 0.8f, 0.8f, 0.096f, 0);
        }

        if (players[4].out == false && players[4].folded == false){
        //bot 4
        al_draw_scaled_rotated_bitmap(card_back, 163.0f, 243.0f, 2008.0+(163/3.0f), 1000.0f, 0.8f, 0.8f, -0.096f, 0);
        al_draw_scaled_rotated_bitmap(card_back, 0.0f, 243.0f, 2008.0-(163/3.0f), 1000.0f, 0.8f, 0.8f, 0.096f, 0);
        }
    }
    
    //flop
    if (round >= 1){
        al_draw_scaled_bitmap(main_card_array[community.card_index[0]], 0.0f, 0.0f, 163.0f, 243.0f, 830.0f, 550.0f, 163.0f, 243.0f, 0);
        al_draw_scaled_bitmap(main_card_array[community.card_index[1]], 0.0f, 0.0f, 163.0f, 243.0f, 1010.0f, 550.0f, 163.0f, 243.0f, 0);
        al_draw_scaled_bitmap(main_card_array[community.card_index[2]], 0.0f, 0.0f, 163.0f, 243.0f, 1190.0f, 550.0f, 163.0f, 243.0f, 0);
    }

    //turn
    if (round >= 2){
        al_draw_scaled_bitmap(main_card_array[community.card_index[3]], 0.0f, 0.0f, 163.0f, 243.0f, 1370.0f, 550.0f, 163.0f, 243.0f, 0);
    }

    //river
    if (round >= 3){
        al_draw_scaled_bitmap(main_card_array[community.card_index[4]], 0.0f, 0.0f, 163.0f, 243.0f, 1550.0f, 550.0f, 163.0f, 243.0f, 0);
    }
}

//show background elements of the game
void display_background(Players player[], ALLEGRO_FONT* font, ALLEGRO_FONT* label_font, const char* player_name, int pot_total, int sb_pos, int call_amount){

    //call/check message for button
    char message[7];
    if (call_amount - player[0].raise_amount <= 0){
        strcpy(message, "Check");
    }
    else{
        strcpy(message, "Call");
    }
    //community cards background
    al_draw_filled_ellipse(1280.0f, 671.5f, 630.0f, 210.0f, al_map_rgb(23,55,23));

    //boxes beside player and bots
    al_draw_filled_rounded_rectangle(880.0f, 1150.0f, 1185.0f, 1300.0f, 10.0f, 10.0f, al_map_rgb(23,55,23));
    al_draw_filled_rounded_rectangle(80.0f, 880.0f, 324.0f, 1000.0f, 8.0f, 8.0f, al_map_rgb(23,55,23));
    al_draw_filled_rounded_rectangle(2084.0f, 880.0f, 2328.0f, 1000.0f, 8.0f, 8.0f, al_map_rgb(23,55,23));
    al_draw_filled_rounded_rectangle(1924.0f, 280.0f, 2168.0f, 400.0f, 8.0f, 8.0f, al_map_rgb(23,55,23));
    al_draw_filled_rounded_rectangle(240.0f, 280.0f, 484.0f, 400.0f, 8.0f, 8.0f, al_map_rgb(23,55,23));

    //player and bot names
    al_draw_text(label_font, al_map_rgb(255, 255, 255), 1062.5f, 1110.0f - (al_get_font_line_height(label_font) / 2.0f), ALLEGRO_ALIGN_RIGHT, player_name);
    al_draw_text(label_font, al_map_rgb(255, 255, 255), 202.0f, 845.0f - (al_get_font_line_height(label_font) / 2.0f), ALLEGRO_ALIGN_CENTRE, "Bot 1");
    al_draw_text(label_font, al_map_rgb(255, 255, 255), 362.0f, 245.0f - (al_get_font_line_height(label_font) / 2.0f), ALLEGRO_ALIGN_CENTRE, "Bot 2");
    al_draw_text(label_font, al_map_rgb(255, 255, 255), 2046.0f, 245.0f - (al_get_font_line_height(label_font) / 2.0f), ALLEGRO_ALIGN_CENTRE, "Bot 3");
    al_draw_text(label_font, al_map_rgb(255, 255, 255), 2206.0f, 845.0f - (al_get_font_line_height(label_font) / 2.0f), ALLEGRO_ALIGN_CENTRE, "Bot 4");

    //call, fold, and raise buttons
    if (player[0].out == false && player[0].folded == false){
    al_draw_filled_rounded_rectangle(1900, 1310, 2100, 1420, 15, 15, al_map_rgb(23,55,23));
    al_draw_text(font, al_map_rgb(255, 255, 255), 2000, 1310 + (110 - al_get_font_line_height(font)) / 2.0f, ALLEGRO_ALIGN_CENTRE, "Raise");
    al_draw_filled_rounded_rectangle(2120, 1310, 2320, 1420, 15, 15, al_map_rgb(23,55,23));
    al_draw_text(font, al_map_rgb(255, 255, 255), 2220, 1310 + (110 - al_get_font_line_height(font)) / 2.0f, ALLEGRO_ALIGN_CENTRE, message);
    al_draw_filled_rounded_rectangle(2340, 1310, 2540, 1420, 15, 15, al_map_rgb(23,55,23));
    al_draw_text(font, al_map_rgb(255, 255, 255), 2440, 1310 + (110 - al_get_font_line_height(font)) / 2.0f, ALLEGRO_ALIGN_CENTRE, "Fold");
    }

    //option button in top right corner
    al_draw_filled_rounded_rectangle(2305, 50, 2535, 150, 15, 15, al_map_rgb(23,55,23));
    al_draw_text(font, al_map_rgb(255, 255, 255), 2420, 50 + (100 - al_get_font_line_height(font)) / 2.0f, ALLEGRO_ALIGN_CENTRE, "Options");

    //display the pot total on the screen 
    al_draw_textf(font, al_map_rgb(255, 255, 255), 1280, 200, ALLEGRO_ALIGN_CENTRE, "Pot: $%d",  pot_total);

    //display button position
    if (sb_pos == 1){
    //player 1
    al_draw_filled_circle(1482.5f, 1225.0f, 48, al_map_rgb(255, 255, 255));
    al_draw_text(label_font, al_map_rgb(0, 0, 0), 1482.5f, 1225.0f - (al_get_font_line_height(label_font) / 2.0f), ALLEGRO_ALIGN_CENTRE, "BTN");
    }
    if (sb_pos == 2){
    //bot 1
    al_draw_filled_circle(552.0f, 940.0f, 45, al_map_rgb(255, 255, 255));
    al_draw_text(label_font, al_map_rgb(0, 0, 0), 552.0f, 940.0f - (al_get_font_line_height(label_font) / 2.0f), ALLEGRO_ALIGN_CENTRE, "BTN");
    }
    if (sb_pos == 3){
    //bot 2
    al_draw_filled_circle(712.0f, 340.0f, 45, al_map_rgb(255, 255, 255));
    al_draw_text(label_font, al_map_rgb(0, 0, 0), 712.0f, 340.0f - (al_get_font_line_height(label_font) / 2.0f), ALLEGRO_ALIGN_CENTRE, "BTN");
    }
    if (sb_pos == 4){
    //bot 3
    al_draw_filled_circle(1696.0f, 340.0f, 45, al_map_rgb(255, 255, 255));
    al_draw_text(label_font, al_map_rgb(0, 0, 0), 1696.0f, 340.0f - (al_get_font_line_height(label_font) / 2.0f), ALLEGRO_ALIGN_CENTRE, "BTN");
    }
    if (sb_pos == 0){
    //bot 4
    al_draw_filled_circle(1856.0f, 940.0f, 45, al_map_rgb(255, 255, 255));
    al_draw_text(label_font, al_map_rgb(0, 0, 0), 1856.0f, 940.0f - (al_get_font_line_height(label_font) / 2.0f), ALLEGRO_ALIGN_CENTRE, "BTN");
    }
}

void display_chips(Players players[], ALLEGRO_FONT* font, ALLEGRO_FONT* player_font){
    const float chip_x[NUMBER_OF_PLAYERS] = {1032.5f, 202.0f, 362.0f, 2046.0f, 2206.0f};
    const float chip_y[NUMBER_OF_PLAYERS] = {1225.0f, 940.0f, 340.0f, 340.0f, 940.0f};

    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        ALLEGRO_FONT* chip_font = i == 0 ? player_font : font;
        const int text_height = al_get_font_line_height(chip_font);
        al_draw_textf(chip_font, al_map_rgb(255, 255, 255), chip_x[i], chip_y[i] - text_height / 2.0f, ALLEGRO_ALIGN_CENTRE, "$%d", players[i].chips);
    }
}

bool name_change(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font, char player_name[256]){
    char input[256];
    snprintf(input, sizeof(input), "%s", player_name);
    int pos = (int)strlen(input);

    while (true){
        al_clear_to_color(bgColour);
        al_draw_text(font, al_map_rgb(255, 255, 255), 1280, 400, ALLEGRO_ALIGN_CENTRE, "Enter name");

        //box to write the name in
        al_draw_filled_rounded_rectangle(880, 500, 1680, 620, 30, 30, al_map_rgb(0,0,128));
        al_draw_textf(font, al_map_rgb(255, 255, 255), 1280, 535, ALLEGRO_ALIGN_CENTRE, "%s_", input);

        //box that is the submit button
        al_draw_filled_rounded_rectangle(1080, 680, 1480, 800, 30, 30, al_map_rgb(0,0,128));
        al_draw_text(font, al_map_rgb(255, 255, 255), 1280, 715, ALLEGRO_ALIGN_CENTRE, "Submit");
        al_flip_display();

        al_wait_for_event(event_queue, &ev);
        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            return false;
        }
        else if (button_pressed(ev, 1080, 680, 1480, 800) || (ev.type == ALLEGRO_EVENT_KEY_CHAR && ev.keyboard.keycode == ALLEGRO_KEY_ENTER)){
            for (int i = 0; i <= pos; i++){
                player_name[i] = input[i];
            }
            return true;
        }
        else if (ev.type == ALLEGRO_EVENT_KEY_CHAR){
            if (ev.keyboard.keycode == ALLEGRO_KEY_BACKSPACE){
                if (pos > 0){
                    input[--pos] = '\0';
                }
            }
        else if (ev.keyboard.unichar >= 32 && ev.keyboard.unichar <= 126 && pos < (int)sizeof(input) - 1){
            input[pos++] = (char)ev.keyboard.unichar;
            input[pos] = '\0';
            }
        }
    }
}

bool get_raise_amount(Players players[], Community community, ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], char* player_name, ALLEGRO_BITMAP* card_back, ALLEGRO_FONT* player_font, int round, ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* label_font,ALLEGRO_FONT* font, int max_amount, int &call_amount, int &pot_total, int sb_pos, ALLEGRO_SAMPLE* sample){
    
    if (max_amount == 0){
        return false;
    }

    char input[11] = "";
    int pos = 0;
    const char* message = "Raise amount";

    while (true){

        al_clear_to_color(bgColour);
        display_background(players, font, label_font, player_name, pot_total, sb_pos, call_amount);
        display_hands(players, community, main_card_array, card_back, round);
        display_chips(players, font, player_font);

        al_draw_filled_rounded_rectangle(1850, 1130, 2150, 1300, 15, 15, al_map_rgb(23,55,23));
        al_draw_text(label_font, al_map_rgb(255, 255, 255), 2000, 1130, ALLEGRO_ALIGN_CENTRE,message);

        al_draw_filled_rounded_rectangle(1870, 1200, 2130, 1285, 10, 10, al_map_rgb(0,0,128));
        al_draw_textf(label_font, al_map_rgb(255, 255, 255), 2000, 1215, ALLEGRO_ALIGN_CENTRE, "$%s_", input);

        al_wait_for_event(event_queue, &ev);
        al_flip_display();
        
        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false);

        }
        //check for aleggro display close or escape key press to exit the function
        if (ev.type == ALLEGRO_EVENT_KEY_DOWN && ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE){
            return false;
        }
        
        if (ev.type == ALLEGRO_EVENT_KEY_CHAR && ev.keyboard.keycode == ALLEGRO_KEY_ENTER){
            long long entered_amount = 0;
            for (int i = 0; i < pos; i++){
                entered_amount = entered_amount * 10 + (input[i] - '0');
            }

            if (entered_amount == 0){
                message = "Enter an amount";
                continue;
            }

            if (entered_amount > max_amount){
                message = "Not enough chips";
                continue;
            }
            
            call_amount += entered_amount;
            int to_pay = call_amount - players[0].raise_amount;
            players[0].chips -= to_pay;
            pot_total += to_pay;
            players[0].raise_amount = call_amount;
            players[0].called += to_pay;

            al_clear_to_color(bgColour);
            display_background(players ,font, label_font, player_name, pot_total, sb_pos, call_amount);
            display_hands(players, community, main_card_array, card_back, round);
            display_chips(players, font, player_font);
            al_flip_display();

            return true;
        }

        //handles backspace and number input( and ONLY integer input)
        else if (ev.type == ALLEGRO_EVENT_KEY_CHAR){
            if (ev.keyboard.keycode == ALLEGRO_KEY_BACKSPACE){
                if (pos > 0){
                    input[--pos] = '\0';
                }
                message = "Raise amount";
            }
            else if (ev.keyboard.unichar >= '0' && ev.keyboard.unichar <= '9' && pos < (int)sizeof(input) - 1){
                input[pos++] = (char)ev.keyboard.unichar;
                input[pos] = '\0';
                message = "Raise amount";
            }
        }
    }
}
//taken from the eample given to us by you (Ms Cullum)
int play_music(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_DISPLAY* display, ALLEGRO_SAMPLE* sample){

    // I found the music on this free website: https://5226399-ost-grand-theft-auto-v.mp3.pm/song/88717331-welcome-to-los-santos/

    /* LOOPS THE SAMPLE UNTIL DISPLAY CLOSES */
    
    al_play_sample(sample, 1.0, 0.0,1.0,ALLEGRO_PLAYMODE_LOOP,NULL);

    al_rest(10.0);

    al_destroy_display(display);
    al_destroy_sample(sample);
    al_stop_samples();
    al_destroy_event_queue(event_queue);
    /*
    al_destroy_display(display);
    al_destroy_sample(sample);
    */
        return 1;
    }



void display_bot_hands(Players players[], ALLEGRO_BITMAP *main_card_array[]){
    
    //bots' hands
    if (players[1].out == false && players[1].folded == false){
    //bot 1
    al_draw_scaled_rotated_bitmap(main_card_array[players[1].card1_index], 163.0f, 243.0f, 400.0+(163/3.0f), 1000.0f, 0.8f, 0.8f, -0.096f, 0);
    al_draw_scaled_rotated_bitmap(main_card_array[players[1].card2_index], 0.0f, 243.0f, 400.0-(163/3.0f), 1000.0f, 0.8f, 0.8f, 0.096f, 0);
    }

    if (players[2].out == false && players[2].folded == false){
    //bot 2
    al_draw_scaled_rotated_bitmap(main_card_array[players[2].card1_index], 163.0f, 243.0f, 560.0+(163/3.0f), 400.0f, 0.8f, 0.8f, -0.096f, 0);
    al_draw_scaled_rotated_bitmap(main_card_array[players[2].card2_index], 0.0f, 243.0f, 560.0-(163/3.0f), 400.0f, 0.8f, 0.8f, 0.096f, 0);
    }

    if (players[3].out == false && players[3].folded == false){
    //bot 3
    al_draw_scaled_rotated_bitmap(main_card_array[players[3].card1_index], 163.0f, 243.0f, 1848.0+(163/3.0f), 400.0f, 0.8f, 0.8f, -0.096f, 0);
    al_draw_scaled_rotated_bitmap(main_card_array[players[3].card2_index], 0.0f, 243.0f, 1848.0-(163/3.0f), 400.0f, 0.8f, 0.8f, 0.096f, 0);
    }

    if (players[4].out == false && players[4].folded == false){
    //bot 4
    al_draw_scaled_rotated_bitmap(main_card_array[players[4].card1_index], 163.0f, 243.0f, 2008.0+(163/3.0f), 1000.0f, 0.8f, 0.8f, -0.096f, 0);
    al_draw_scaled_rotated_bitmap(main_card_array[players[4].card2_index], 0.0f, 243.0f, 2008.0-(163/3.0f), 1000.0f, 0.8f, 0.8f, 0.096f, 0);
    }
}

//show raise amount
void display_action(Players player[], int player_index, ALLEGRO_FONT *Label_font){

    //taken from chip position for each player and subtract 100 from y
    const float chip_x[NUMBER_OF_PLAYERS] = {1032.5f, 202.0f, 362.0f, 2046.0f, 2206.0f};
    const float chip_y[NUMBER_OF_PLAYERS] = {1325.0f, 1040.0f, 440.0f, 440.0f, 1040.0f};

    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        if (player[i].folded == false && player[i].out == false && player[i].called != 0){
            char call_amount_str[10];
            snprintf(call_amount_str, sizeof(call_amount_str), "%d$", player[i].called);
            al_draw_text(Label_font, al_map_rgb(255, 255, 255), chip_x[i], chip_y[i], 0, call_amount_str);
        }
    }
}