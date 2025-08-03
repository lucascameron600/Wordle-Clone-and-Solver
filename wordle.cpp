#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <random>
#include "wordleFuncs.h"
#include <chrono>
#include <thread>

using namespace std;
//For this wordle clone I decided to implement a few advance features that I have listed below
//
//1. Integrated wordle solver loops through possible words left and provides them to you in game. enter 0 at the start for integrated solver
//2. Colored text helps provide better visual output
//3. Using the random library and mersenne twister RNG to generate random numbers
//
//The wordle solver is very simplistic and it has a hard time dealing with the cases where you have multiple characters I think more time I would have been able to do it.
//
//

int main(){




ifstream list("words.txt");
string line;
string guess = "";
vector<string> wordvector;


//create vector with words
if(list.is_open()==false) exit(0);

while (getline(list, line)){

    wordvector.push_back(line);
}
//mersenne twister for extra random

random_device randy;
mt19937 gen(randy());
uniform_int_distribution<int> spread(0, wordvector.size()-1);


//main instrucitons

cout << "\nWelcome to Lukes wordle clone\n"
"A random word will be selected\n"
"You will then try to guess the random word\n"
"You will be provided with feedback\n"
"A green ^ means you guessed the correct position and identity of the character\n"
"A Red X mean the guessed character is no where in the wordle word\n"
"A yellow ? means you guessed the correct identity of the character but not the right postion\n"
"You will have six guesses\n"
"Good luck soldier"<< endl;
this_thread::sleep_for(std::chrono::seconds(1));
cout << "\nEnter any character to start the game or enter q to quit (Enter 0 for the integrated wordle solver)" << endl;
//variable for game mode
char entergameorquit;

cin >> entergameorquit;
//exit game if quit
if(entergameorquit=='q')  exit(0);

cout << "\nGenerating word..." << endl;
this_thread::sleep_for(std::chrono::seconds(1));
string randomword = "";
//this generates the word in a range from 0 to the size of the vector
randomword = wordvector[spread(gen)];

cout << "\033[1;36mpsst the solution is: \033[1;0m" << "\033[1;36m" << randomword << "!\033[1;0m" << endl;

int turns = 0;

//GAME LOOP
while(turns<6){


this_thread::sleep_for(std::chrono::seconds(1));
    turns++;

cout << "\n\033[1;331mTurn #\033[1;0m" << turns;
//INVALID WORD LOOP
cout << " > ";
bool ready = false;
while(ready == false){
    cin >> guess;
    if(validWord(wordvector, guess) == true){
        ready = true;
       
    } 
    else  cout << "invalid word try again" << endl;

}

// get the string for the feedback and stylize it
string guessverified = checkGuess(guess, randomword);
string style = stylizedguess(guessverified);


cout << "\n" << guess << endl;
cout << style << "\n" << endl;

// get the possible word list for the solver
vector<string> wordsleft =  possibleWords(guess, guessverified, wordvector);
//loop for the solver which will display the solutions if they are under a certian amount or just cout the word left int
if(entergameorquit == '0'){
if(wordsleft.size()==1){

}
else if(wordsleft.size()< 20){
    cout << "Here are some possible solutions!" << endl;
    for(int i = 0; i<wordsleft.size(); i++)
        cout << "\033[1;32m" << wordsleft[i] << " \033[1;0m";
        
}
else{
    cout << "\npossible words left = ";
    cout << wordsleft.size() << endl;
}
cout << "\n";}

//for(int i = 0; i< wordsleft.size(); i++)
    //cout << wordsleft[i] << endl;


//If the player guesses the word
if(guess == randomword){


    cout << "WORD GUESSED!!!" << endl;
    this_thread::sleep_for(std::chrono::seconds(2));
        cout << "Would you like to try again? y for yes n for no" << endl;
            char tryagain;
            cin >> tryagain;
    if(tryagain == 'y'){
                randomword = wordvector[spread(gen)];
                cout << "\033[1;36mpsst the solution is: \033[1;0m" << "\033[1;36m" << randomword << "!\033[1;0m" << endl;
                turns = 0;
            }
    else if(tryagain =='n'){
                cout << "Thanks for playing come back soon" << endl;
                turns+= 20;
            }
}
//Ift the player loses or wants to try again
if(turns == 6){
        cout << "You suck really bad at this game, too many turns, would you like to try again? y for yes n for no" << endl;
            char tryagain;
            cin >> tryagain;
    if(tryagain == 'y'){
                randomword = wordvector[spread(gen)];
                cout << "\033[1;36mpsst the solution is: \033[1;0m" << "\033[1;36m" << randomword << "!\033[1;0m" << endl;
                turns = 0;
            }
    else if(tryagain =='n'){
                cout << "Thanks for playing come back soon " << endl;
                turns+= 20;
            }

        

    }




}
    
    



    return 0;

}