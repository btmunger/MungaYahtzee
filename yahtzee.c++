#include <iostream>
#include <random>
#include <windows.h> // for time delay
#include <ctime>     // for random seed
#include <algorithm> // for find function

using namespace std;

void display_board() {

}

void print_roll_msg(int rolls) {
    switch (rolls) {
        case 0:
            cout << "1st dice roll..." << endl;
            break;
        case 1:
            cout << "2nd dice roll..." << endl;
            break;
        case 2:
            cout << "3rd dice roll..." << endl;
            break;
    }
}

/* Method for rolling the five dice, producing five random numbers */
void roll_dice(int dice_results[], char keep_arr[], int rolls) {
    print_roll_msg(rolls);
    Sleep(1000);

    static mt19937 rng(time(nullptr));
    uniform_int_distribution<int> dist(1, 6);

    for (int i = 0; i < 5; i++) {
        dice_results[i] = dist(rng);
    }
}

void select_category(int dice_results[]) {
    
}

void hold_dye(char keep_array[]) {

}

/* Method for printing the current hand of dice */
void print_dice_hand(int dice_results[]) {
    for (int i = 0; i < 5; i++) {
        if (i != 4)
            cout << dice_results[i] << " ";
        else
            cout << dice_results[i] << endl; 
    }
}

/* Method for printing an empty hand of dice */
void print_empty_dice_hand() {
    for (int i = 0; i < 5; i++) {
        if (i != 4)
            cout << "-" << " ";
        else
            cout << "-" << endl; 
    }
}

/* Method for displaying current dice, the held dice, and user options */
void show_options(int rolls, int dice_results[], char keep_array[]) {
    cout << "Dice: ";
    if (rolls == 0) {
        print_empty_dice_hand();
    } else {
        print_dice_hand(dice_results);
    }

    cout << "Held: ";
    for (int i = 0; i < 5; i++) {
        if (i != 4)
            cout << keep_array[i] << " ";
        else
            cout << keep_array[i] << endl;
    }

    // Print message
    cout << endl;
    cout << "Menu:" << endl;
    cout << "1-5   toggle dye hold" << endl;
    cout << "R     roll dice" << endl;
    cout << "S     select scoring category" << endl;
    cout << "V     view yahtzee board" << endl;
    cout << "Q     quit game" << endl;
    cout << endl;
    cout << "Choice: ";
}


/* Method for handling the players turn logic */
void player_turn() {
    int dice_results[5] = {-1, -1, -1, -1, -1};
    char keep_array[5] = {'N', 'N', 'N', 'N', 'N'};
    char accepted_input[13] = {'r', 'R', 's', 'S', 'v', 'V', 'q', 'Q', '1', '2', '3', '4', '5'};
    int rolls = 0;

    while (rolls < 3) {
        // Display options to user
        show_options(rolls, dice_results, keep_array);
        char input = '0';
        cin >> input;

        // Ensure user selects a correct option
        while (find(begin(accepted_input), end(accepted_input), input) == end(accepted_input)) {
            cout << "Please enter a valid option: ";
            cin >> input;
        }

        cout << endl;

        // Keep particular dye
        if (input == '1' || input == '2' || input == '3' || input == '4' || input == '5') {
             if (rolls == 0)
                cout << "You must roll the dice first! " << endl;
            else
                hold_dye(keep_array); 
        // Roll dice 
        } else if (input == 'r' || input == 'R') {
            roll_dice(dice_results, keep_array, rolls);
            rolls++;
        // Select category for points 
        } else if (input == 's' || input == 'S') {
            if (rolls == 0)
                cout << "You must roll the dice first! " << endl;
            else
                select_category(dice_results); 
        // View yahtzee board
        } else if (input == 'v' || input == 'V') {
            display_board();
        // Quit game
        } else if (input == 'q' || input == 'Q') {
            cout << "See ya! " << endl;
            return;
        }
    }
}

/* Method for printing the game into message */
void print_game_start() {
    cout << "-------------------------" << endl;
    cout << "Welcome to MUNGA YAHTZEE!" << endl;
    cout << "Written by B. Munga, 2026" << endl;
    cout << "-------------------------" << endl;
    cout << endl;
}

/* Main method */
int main() {
    print_game_start();
    int turn_count = 13;

    while(turn_count > 0) {
        player_turn();
        turn_count--;
    }
    return 0;
}