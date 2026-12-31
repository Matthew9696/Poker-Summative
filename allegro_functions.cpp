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
bool initialize(ALLEGRO_DISPLAY*& display, ALLEGRO_EVENT_QUEUE*& event_queue, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_BITMAP*& card_back, ALLEGRO_FONT*& font, ALLEGRO_FONT *&label_font, ALLEGRO_FONT *&player_font, ALLEGRO_SAMPLE *&sample, Players players[], int int_card_array[DECK_SIZE]){

	// Initialize Allegro and check everything
    if (!al_init()) {
        printf("Failed to initialize Allegro.\n");
        return false;
    }

    //create display window
    display = al_create_display(SCREEN_W, SCREEN_H);
    if (!display) {
        printf("Failed to create display.\n");
        return false;
    }

    if (!al_init_image_addon()) {
        printf("Failed to initialize Allegro image addon.\n");
        return false;
    }

    //initialize the font addonst
    al_init_font_addon();
    if (!al_init_ttf_addon()) {
        printf("Failed to initialize Allegro TTF addon.\n");
        return false;
    }
    if (!al_init_primitives_addon()) {
        printf("Failed to initialize Allegro primitives addon.\n");
        return false;
    }

    //install allegro addons for mouse input
    if (!al_install_mouse()) {
        printf("Failed to install mouse.\n");
        return false;
    }

    //install allegro addons for keyboard input
    if (!al_install_keyboard()) {
        printf("Failed to install keyboard.\n");
        return false;
    }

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

    if (!initialize_equity_calc()){
        printf("Failed to initialize equity calculator.\n");
        return false;
    }

    //load font
    font = al_load_ttf_font("assets/jersey 93.ttf", 50, 0);
    if (!font){
        printf("Failed to load font: assets/jersey 93.ttf\n");
        return false;
    }

    //load label_font
    label_font = al_load_ttf_font("assets/jersey 93.ttf", 40, 0);
    if (!label_font) {
        printf("Failed to load label font: assets/jersey 93.ttf\n");
        return false;
    }

    //load player_font
    player_font = al_load_ttf_font("assets/jersey 93.ttf", 75, 0);
    if (!player_font) {
        printf("Failed to load player chip font: assets/jersey 93.ttf\n");
        return false;
    }

    //load music
    sample= al_load_sample("assets/main_theme.wav");
    if (!sample){
        printf( "Audio clip sample not loaded!\nX" );
        return false;
    }

    card_back = al_load_bitmap("cards/card_back.png");
    if (!card_back) {
        printf("Failed to load card back image: cards/card_back.png\n");
        return false;
    }

    //set bitmap flags
    al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);

    //set window title
    al_set_window_title(display, "Matthew Goddard and Adam Eldery - Ontario Hold'em");

    event_queue = al_create_event_queue();
    if (!event_queue) {
        printf("Failed to create event queue.\n");
        return false;
    }

    //Reads in the chip count values from chip_counts.txt
    FILE* file = fopen("assets/chip_counts.txt", "r");
    if (file) {
        for (int i = 0; i < NUMBER_OF_PLAYERS; i++) {
            int player_id;
            int chip_count;

            if (fscanf(file, "%d %d", &player_id, &chip_count) == 2) {
                if (player_id == i) {
                    players[i].chips = chip_count;
                } else {
                    printf("Unexpected player ID %d at player %d\n", player_id, i);
                    players[i].chips = 1000;
                }
            } else {
                printf("Error reading chip count for player %d\n", i);
                players[i].chips = 1000;
            }
        }
        fclose(file);
    } else {
        printf("Could not open assets/chip_counts.txt. Using default chip counts.\n");
        for (int i = 0; i < NUMBER_OF_PLAYERS; i++) {
            players[i].chips = 1000;
        }
    }

    //event sources for the display, mouse, and keyboard
    al_register_event_source(event_queue, al_get_display_event_source(display));
    al_register_event_source(event_queue, al_get_mouse_event_source());
    al_register_event_source(event_queue, al_get_keyboard_event_source());

    //play sample
    al_play_sample(sample, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_LOOP, NULL);

    //importing the card bitmaps into the matrix
    import_cards(main_card_array, int_card_array);

    //successfull initialization
    return true;
}

//function to check if a button was clicked
bool button_pressed(ALLEGRO_EVENT event, int button_x, int button_y, int button_x2, int button_y2) {
    //check event type
    if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
        int mouse_x = event.mouse.x;
        int mouse_y = event.mouse.y;

        //check to see if the mouse is inside the boundaries of the button
        if (mouse_x >= button_x && mouse_x <= button_x2 && mouse_y >= button_y && mouse_y <= button_y2) {
            return true;
        }
    }
    return false;
}

bool lose_screen(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT &ev, ALLEGRO_FONT* font){
    // Keep showing the loss prompt until the player restarts or closes the window.
    while (true){
        al_clear_to_color(bgColour);
        al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_W / 2, 400,
            ALLEGRO_ALIGN_CENTRE, "You ran out of chips!");
        al_draw_filled_rounded_rectangle(880, 640, 1680, 800, 30, 30, al_map_rgb(0, 0, 128));
        al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_W / 2, 690,
            ALLEGRO_ALIGN_CENTRE, "Restart with $1000");
        al_flip_display();

        al_wait_for_event(event_queue, &ev);
        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            return false;
        }
        if (button_pressed(ev, 880, 640, 1680, 800)){
            return true;
        }
    }
}

//start the game on the main screen
int title_screen(Players players[], ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font, char *player_name){
    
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
            int menu_selection = option_screen(players, event_queue, ev, font);
            //if they select to exit game
            if (menu_selection == 0){
                return 0;
            }
            //if they select to change their name
            if (menu_selection == 1 && !name_change(event_queue, ev, font, player_name)){
                return 0;
            }
            //if they select to reset chip count
            if (menu_selection == 2){
                return 2;
            }
            if (menu_selection == 3){
                return 1;
            }
        }
        else if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            return 0;
        }
    }
}

int option_screen(Players players[], ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font){
    ALLEGRO_MIXER *mixer = al_get_default_mixer();
    if (!mixer){
        printf("Failed to get the default audio mixer.\n");
        return 0;
    }

    const int slider_x = 900;
    const int slider_top = 400;
    const int slider_bottom = 1000;
    float volume = al_get_mixer_gain(mixer);
    bool dragging_volume = false;

    while (true){
        al_clear_to_color(bgColour);
        al_draw_filled_rounded_rectangle(1080, 400, 1480, 580, 30, 30, al_map_rgb(0,0,128));
        al_draw_text(font, al_map_rgb(255, 255, 255), 1280, 450, ALLEGRO_ALIGN_CENTRE, "Change Name");

        al_draw_filled_rounded_rectangle(1080, 610, 1480, 790, 30, 30, al_map_rgb(0,0,128));
        al_draw_text(font, al_map_rgb(255, 255, 255), 1280,
            610 + (180 - al_get_font_line_height(font)) / 2, ALLEGRO_ALIGN_CENTRE, "Reset Game");

        al_draw_filled_rounded_rectangle(1080, 820, 1480, 1000, 30, 30, al_map_rgb(0,0,128));
        al_draw_text(font, al_map_rgb(255, 255, 255), 1280,
            820 + (180 - al_get_font_line_height(font)) / 2, ALLEGRO_ALIGN_CENTRE, "Back");

        al_draw_textf(font, al_map_rgb(255, 255, 255), slider_x, 330, ALLEGRO_ALIGN_CENTRE,
            "Music Volume: %d%%", (int)(volume * 100 + 0.5f));
        int volume_y = slider_bottom - (int)((slider_bottom - slider_top) * volume);
        al_draw_filled_rounded_rectangle(slider_x - 8, slider_top, slider_x + 8, slider_bottom,
            8, 8, al_map_rgb(70, 70, 70));
        al_draw_filled_rounded_rectangle(slider_x - 8, volume_y, slider_x + 8, slider_bottom,
            8, 8, al_map_rgb(0, 0, 128));
        al_draw_filled_circle(slider_x, volume_y, 16, al_map_rgb(255, 255, 255));
        al_flip_display();

        al_wait_for_event(event_queue, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            return 0;
        }

        //Change name
        if (button_pressed(ev, 1080, 400, 1480, 580)){
            return 1;
        }

        //reset game button
        else if(button_pressed(ev, 1080, 610, 1480, 790)){
                FILE* file = fopen("assets/chip_counts.txt", "w");
                if (file) {
                    for (int i = 0; i < NUMBER_OF_PLAYERS; i++) {
                        fprintf(file, "%d %d\n", i, 1000);
                        players[i].chips = 1000;
                    }
                    fclose(file);
                } else {
                    printf("Could not open chip_counts.txt\n"); 
                }
            return 2;
        }
        
        // back button
        else if (button_pressed(ev,1080, 820, 1480, 1000)){
            return 3;
        }

        bool update_volume = false;
        if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN &&
            ev.mouse.x >= slider_x - 25 && ev.mouse.x <= slider_x + 25 &&
            ev.mouse.y >= slider_top - 15 && ev.mouse.y <= slider_bottom + 15){
            dragging_volume = true;
            update_volume = true;
        }
        else if (ev.type == ALLEGRO_EVENT_MOUSE_AXES && dragging_volume){
            update_volume = true;
        }
        else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_UP && dragging_volume){
            update_volume = true;
            dragging_volume = false;
        }

        if (update_volume){
            int mouse_y = ev.mouse.y;
            if (mouse_y < slider_top){
                mouse_y = slider_top;
            }
            else if (mouse_y > slider_bottom){
                mouse_y = slider_bottom;
            }

            volume = (float)(slider_bottom - mouse_y) / (slider_bottom - slider_top);
            if (!al_set_mixer_gain(mixer, volume)){
                printf("Failed to change music volume.\n");
            }
        }
    }
}

//function that ends the code
void end_game(ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* card_back, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_FONT* player_font, ALLEGRO_FONT* font, ALLEGRO_FONT* label_font, ALLEGRO_SAMPLE* sample, bool error, Players players[], int int_card_array[DECK_SIZE], Community community, int ties_array[NUMBER_OF_PLAYERS], int wins_array[NUMBER_OF_PLAYERS]){
    
    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        players[i].total_bet += players[i].raise_amount;
        players[i].chips += players[i].total_bet;
        players[i].total_bet = 0;
    }

    //destroy all bitmaps, 
    for(int i = 0; i < DECK_SIZE; i++){
        if (main_card_array[i]){
            al_destroy_bitmap(main_card_array[i]);
        }
    }

    //writes the end chip counts to chip_counts.txt
    FILE* file = fopen("assets/chip_counts.txt", "w");
    if (file) {
        for (int i = 0; i < NUMBER_OF_PLAYERS; i++) {
            fprintf(file, "%d %d\n", i, players[i].chips);
        }
        fclose(file);
    } else {
        printf("Could not open chip_counts.txt\n"); 
    }


    //detroyes bitmaps, event queue, fonts and samples (for the music)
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
void display_background(Players player[], ALLEGRO_FONT* font, ALLEGRO_FONT* label_font, const char* player_name, const Community &community, int sb_pos, int call_amount){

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
    al_draw_textf(font, al_map_rgb(255, 255, 255), 1280, 200, ALLEGRO_ALIGN_CENTRE, "Pot: $%d",  community.total_pot);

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

//show chip count for each player
void display_chips(Players players[], ALLEGRO_FONT* font, ALLEGRO_FONT* player_font){
    const float chip_x[NUMBER_OF_PLAYERS] = {1032.5f, 202.0f, 362.0f, 2046.0f, 2206.0f};
    const float chip_y[NUMBER_OF_PLAYERS] = {1225.0f, 940.0f, 340.0f, 340.0f, 940.0f};

    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        ALLEGRO_FONT* chip_font;
        if (i == 0){
            chip_font = player_font;
        } else {
            chip_font = font;
        }
        int text_height = al_get_font_line_height(chip_font);
        al_draw_textf(chip_font, al_map_rgb(255, 255, 255), chip_x[i], chip_y[i] - text_height / 2.0f, ALLEGRO_ALIGN_CENTRE, "$%d", players[i].chips);
    }
}

//change player name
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

//get the raise amount from the player
bool get_raise_amount(Players players[], Community &community, ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], char* player_name, ALLEGRO_BITMAP* card_back, ALLEGRO_FONT* player_font, int round, ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* label_font,ALLEGRO_FONT* font, int max_amount, int &call_amount, int sb_pos, ALLEGRO_SAMPLE* sample, int int_card_array[DECK_SIZE], int ties_array[NUMBER_OF_PLAYERS], int wins_array[NUMBER_OF_PLAYERS]){
    
    if (max_amount == 0){
        return false;
    }

    char input[11] = "";
    int pos = 0;
    const char* message = "Raise amount";

    while (true){


        display_all(players, community, main_card_array, card_back, font, label_font, player_font, player_name, sb_pos, call_amount, round);
        al_draw_filled_rounded_rectangle(1850, 1130, 2150, 1300, 15, 15, al_map_rgb(23,55,23));
        al_draw_text(label_font, al_map_rgb(255, 255, 255), 2000, 1130, ALLEGRO_ALIGN_CENTRE,message);
        al_draw_filled_rounded_rectangle(1870, 1200, 2130, 1285, 10, 10, al_map_rgb(0,0,128));
        al_draw_textf(label_font, al_map_rgb(255, 255, 255), 2000, 1215, ALLEGRO_ALIGN_CENTRE, "$%s_", input);
        al_flip_display();

        al_wait_for_event(event_queue, &ev);
        
        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            end_game(display, card_back, main_card_array, event_queue, player_font, font, label_font, sample, false, players, int_card_array, community, ties_array, wins_array);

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
            add_to_pot(players, community, 0, call_amount);

            display_all(players, community, main_card_array, card_back, font, label_font, player_font, player_name, sb_pos, call_amount, round);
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

//Show each player's most recent action.
void display_action(Players player[], ALLEGRO_FONT *Label_font){

    const float chip_x[NUMBER_OF_PLAYERS] = {1032.5f, 202.0f, 362.0f, 2046.0f, 2206.0f};
    const float chip_y[NUMBER_OF_PLAYERS] = {1325.0f, 1040.0f, 440.0f, 440.0f, 1040.0f};

    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        if (player[i].out || player[i].action_played < 0){
            continue;
        }

        char action_message[32];
        switch (player[i].action_played){
            case 0:
                snprintf(action_message, sizeof(action_message), "Fold");
                break;
            case 1:
                snprintf(action_message, sizeof(action_message), "Check");
                break;
            case 2:
                snprintf(action_message, sizeof(action_message), "Called $%d", player[i].raise_amount);
                break;
            case 3:
                snprintf(action_message, sizeof(action_message), "Raised by $%d", player[i].last_action_amount);
                break;
            default:
                continue;
        }

        al_draw_text(Label_font, al_map_rgb(255, 255, 255), chip_x[i], chip_y[i],
            ALLEGRO_ALIGN_CENTRE, action_message);
    }
}

void display_winner(int winner, const char *player_name, ALLEGRO_FONT *font){
    if (winner == 0){
        al_draw_textf(font, al_map_rgb(255, 215, 0), SCREEN_W / 2, 70,
            ALLEGRO_ALIGN_CENTRE, "%s wins!", player_name);
    }
    else if (winner > 0 && winner < NUMBER_OF_PLAYERS){
        al_draw_textf(font, al_map_rgb(255, 215, 0), SCREEN_W / 2, 70,
            ALLEGRO_ALIGN_CENTRE, "Bot %d wins!", winner);
    }
    else{
        al_draw_text(font, al_map_rgb(255, 215, 0), SCREEN_W / 2, 70,
            ALLEGRO_ALIGN_CENTRE, "Split pot!");
    }
}

void display_all(Players players[], Community community, ALLEGRO_BITMAP *main_card_array[], ALLEGRO_BITMAP *card_back, ALLEGRO_FONT *font, ALLEGRO_FONT *label_font, ALLEGRO_FONT *player_font, const char *player_name, int sb_pos, int call_amount, int round){
    al_clear_to_color(bgColour);
    display_background(players, font, label_font, player_name, community, sb_pos, call_amount);
    display_hands(players, community, main_card_array, card_back, round);
    display_chips(players, font, player_font);
    display_action(players, label_font);
}

bool custom_wait(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT &ev, float wait_time, bool skipable, Players players[], ALLEGRO_FONT* font, char player_name[256]){
    //wait one second between player turns, but let the player close the display
    float end_time = al_get_time() + wait_time;
    while (true){
        float remaining = end_time - al_get_time();
        if (remaining <= 0){
            break;
        }
        if (al_wait_for_event_timed(event_queue, &ev, remaining)){
            if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
                return false;
            }
            if (button_pressed(ev, 2305, 50, 2535, 150)){
                int menu_selection = option_screen(players, event_queue, ev, font);
                if (menu_selection == 0){
                    return false;
                }
                if (menu_selection == 1 && !name_change(event_queue, ev, font, player_name)){
                    return false;
                }
            }
        }
        if (ev.type == ALLEGRO_EVENT_KEY_DOWN && skipable){
                if (ev.keyboard.keycode == ALLEGRO_KEY_ENTER){
                    break;
            }
        }
    }
    return true;
}