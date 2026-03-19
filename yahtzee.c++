#include <iostream>
#include <random>
#include <windows.h> // for time delay
#include <ctime>     // for random seed

using namespace std;

/* Method for rolling the five dice, producing five random numbers */
void roll_dice(int dice_results[], int keep_arr[]) {
    cout << "Rolling dice..." << endl;

    static mt19937 rng(time(nullptr));
    uniform_int_distribution<int> dist(1, 6);

    for (int i = 0; i < 5; i++) {
        dice_results[i] = dist(rng);
    }
}

/* Method for printing the current hand of dice */
void print_dice_hand(int dice_results[]) {
    cout << "You rolled: ";
    for (int i = 0; i < 5; i++) {
        if (i != 4)
            cout << dice_results[i] << ", ";
        else
            cout << dice_results[i] << endl; 
    }
}

/* Method for handling the players turn logic */
void player_turn() {
    int dice_results[5] = {-1, -1, -1, -1, -1};
    int keep_array[5] = {0, 0, 0, 0, 0};
    int rolls = 0;

    while (rolls < 3) {
        cout << "Press 'R' to roll!" << endl;
        char input = '0';
        cin >> input;
        while (input != 'R' && input != 'r') {
            cout << "Please press 'R' to roll." << endl;
            cin >> input;
        }

        cout << "Rolling..." << endl;
        Sleep(1000);
        roll_dice(dice_results, keep_array);

        print_dice_hand(dice_results);
        rolls++;
    }

    return;
}

/* Method for printing the game into message */
void print_game_start() {
    cout << "-------------------------" << endl;
    cout << "Welcome to MUNGA YAHTZEE!" << endl;
    cout << "Written by B. Munga, 2026" << endl;
    cout << "-------------------------" << endl;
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