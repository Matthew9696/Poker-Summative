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

//start the game on the main screen
int title_screen(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font){
    
    //set screen and create the start buttons
    al_clear_to_color(bgColour);
    al_draw_filled_rounded_rectangle(1080, 580, 1480, 800, 30, 30, al_map_rgb(0,0,128));

    al_draw_text(font, al_map_rgb(255, 255, 255), 1280, 650, ALLEGRO_ALIGN_CENTRE, "Start Game");
    al_flip_display();

    //check to see if the button is pressed or if the display is closed
    while (true){
        al_wait_for_event(event_queue, &ev);
        if (button_pressed(ev, 1080, 580, 1480, 800)){
            return 0;
        }
        else if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            return 1;
        }
    }
}

//function that ends the code
void end_game(ALLEGRO_DISPLAY* display, ALLEGRO_BITMAP* card_back, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_EVENT_QUEUE *event_queue, bool error){
    
    //destroy all bitmaps, display, and event queue
    for(int i = 0; i < DECK_SIZE; i++){
        if (main_card_array[i]){
            al_destroy_bitmap(main_card_array[i]);
        }
    }
    al_destroy_bitmap(card_back);
    al_destroy_display(display);
    al_destroy_event_queue(event_queue);

    //if there was an error, exit with an error code, otherwise exit normally
    if(error){exit(1);}
    else{exit(0);}
}

//show hands on screen
void display_hands(Players players[], Community community, ALLEGRO_BITMAP* main_card_array[DECK_SIZE], ALLEGRO_BITMAP* card_back, int round){

    //Player's hand
    al_draw_scaled_rotated_bitmap(main_card_array[players[0].card1_index], 81.5f, 243.0f, 1255.0f, 1300.0f, 1.0f, 1.0f, -0.096f, 0);
    al_draw_scaled_rotated_bitmap(main_card_array[players[0].card2_index], 81.5f, 243.0f, 1305.0f, 1300.0f, 1.0f, 1.0f, 0.096f, 0);

    //bots' hands

    //bot 1
    al_draw_scaled_rotated_bitmap(card_back, 163.0f, 243.0f, 400.0+(163/3.0f), 1000.0f, 0.8f, 0.8f, -0.096f, 0);
    al_draw_scaled_rotated_bitmap(card_back, 0.0f, 243.0f, 400.0-(163/3.0f), 1000.0f, 0.8f, 0.8f, 0.096f, 0);

    //bot 2
    al_draw_scaled_rotated_bitmap(card_back, 163.0f, 243.0f, 2160.0+(163/3.0f), 1000.0f, 0.8f, 0.8f, -0.096f, 0);
    al_draw_scaled_rotated_bitmap(card_back, 0.0f, 243.0f, 2160.0-(163/3.0f), 1000.0f, 0.8f, 0.8f, 0.096f, 0);

    //bot 3
    al_draw_scaled_rotated_bitmap(card_back, 163.0f, 243.0f, 2000.0+(163/3.0f), 400.0f, 0.8f, 0.8f, -0.096f, 0);
    al_draw_scaled_rotated_bitmap(card_back, 0.0f, 243.0f, 2000.0-(163/3.0f), 400.0f, 0.8f, 0.8f, 0.096f, 0);

    //bot 4
    al_draw_scaled_rotated_bitmap(card_back, 163.0f, 243.0f, 560.0+(163/3.0f), 400.0f, 0.8f, 0.8f, -0.096f, 0);
    al_draw_scaled_rotated_bitmap(card_back, 0.0f, 243.0f, 560.0-(163/3.0f), 400.0f, 0.8f, 0.8f, 0.096f, 0);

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
void display_background(void){
    //community cards background
    al_draw_filled_ellipse(1280.0f, 671.5f, 630.0f, 210.0f, al_map_rgb(23,55,23));

    //boxes beside player and bots
    al_draw_filled_rounded_rectangle(880.0f, 1150.0f, 1185.0f, 1300.0f, 10.0f, 10.0f, al_map_rgb(23,55,23));
    al_draw_filled_rounded_rectangle(80.0f, 880.0f, 324.0f, 1000.0f, 8.0f, 8.0f, al_map_rgb(23,55,23));
    al_draw_filled_rounded_rectangle(2084.0f, 880.0f, 2328.0f, 1000.0f, 8.0f, 8.0f, al_map_rgb(23,55,23));
    al_draw_filled_rounded_rectangle(1924.0f, 280.0f, 2168.0f, 400.0f, 8.0f, 8.0f, al_map_rgb(23,55,23));
    al_draw_filled_rounded_rectangle(240.0f, 280.0f, 484.0f, 400.0f, 8.0f, 8.0f, al_map_rgb(23,55,23));
}

void display_chips(Players players[], ALLEGRO_FONT* font){
    const float chip_x[NUMBER_OF_PLAYERS] = {1032.5f, 202.0f, 2346.0f, 2186.0f, 362.0f};
    const float chip_y[NUMBER_OF_PLAYERS] = {1225.0f, 940.0f, 940.0f, 340.0f, 340.0f};
    const int text_height = al_get_font_line_height(font);

    for (int i = 0; i < NUMBER_OF_PLAYERS; i++){
        al_draw_textf(font, al_map_rgb(255, 255, 255), chip_x[i],
                      chip_y[i] - text_height / 2.0f, ALLEGRO_ALIGN_CENTRE,
                      "$%d", players[i].chips);
    }
}

//function to create a call button and check if it is pressed
void call_button(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font){
    
    //set screen and create the start buttons
    al_draw_filled_rounded_rectangle(2110, 1170, 2510, 1390, 30, 30, al_map_rgb(0,0,0));

    al_draw_text(font, al_map_rgb(255, 255, 255), 2310, 1240, ALLEGRO_ALIGN_CENTRE, "Call");
    al_flip_display();

    //check to see if the button is pressed or if the display is closed
    while (true){
        al_wait_for_event(event_queue, &ev);
        if (button_pressed(ev, 2110, 1170, 2510, 1390)){
            //output for the call button being pressed, will be replaced with the actual logic later
            printf("Call button pressed\n");
        }
        else if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            //exit the game if the display is closed
            al_destroy_event_queue(event_queue);
            al_destroy_display(al_get_current_display());
            al_destroy_font(font);
            exit(0);
        }
    }
}

void fold_button(ALLEGRO_EVENT_QUEUE *event_queue, ALLEGRO_EVENT ev, ALLEGRO_FONT* font){
    
    //set screen and create the start buttons
    al_draw_filled_rounded_rectangle(1700, 1170, 2100, 1390, 30, 30, al_map_rgb(0,0,0));

    al_draw_text(font, al_map_rgb(255, 255, 255), 1900, 1240, ALLEGRO_ALIGN_CENTRE, "Fold");
    al_flip_display();

    //check to see if the button is pressed or if the display is closed
    while (true){
        al_wait_for_event(event_queue, &ev);
        if (button_pressed(ev, 1700, 1170, 2100, 1390)){
            //output for the call button being pressed, will be replaced with the actual logic later
            printf("Fold button pressed\n");
        }
        else if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            //exit the game if the display is closed
            al_destroy_event_queue(event_queue);
            al_destroy_display(al_get_current_display());
            al_destroy_font(font);
            exit(0);
        }
    }
}