#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;


//valid word searches with a basic for loop
bool validWord(const vector<string> &list, const string &guess){
//Please add lowercase functionality.. Nevermind dont add that it breaks the game

    for(int i =0; i< list.size(); i++){
        if(guess == list[i]){
        return true;
    }

}
return false;
}
//Check guess will iterate through the words and return a value this is basicly the wordle funciton
string checkGuess(const string &guess, const string &wordle){

    string answerString = "";
    string lowerguess = "";
    string lettersfound = "";

    for(int i =0; i<guess.size(); i++){
        char a = tolower(guess[i]);
        lowerguess.push_back(a);
    }
    
    for(int i = 0; i<guess.size(); i++){
        
        
        if(lowerguess[i] == wordle[i]){
            // answerString += "\033[1;32m^\033[1;0m";
            answerString += '^';
            lettersfound.push_back(lowerguess[i]);
        }
            else if(wordle.find(lowerguess[i]) == string::npos)
                // answerString += "\033[1;31mX\033[1;0m";
                answerString += 'X';
            else if(wordle.find(lowerguess[i]) != string::npos&& lettersfound.find(lowerguess[i]) == string::npos)
                // answerString += "\033[1;33m?\033[1;0m";
                answerString += '?';
            else answerString += "X";
            
    }
    

return answerString;
}

//Here is the bulk of the wordle solver... It is simple iterates through every letter in every word to figure out if the word could be a match, it is very slow and sucks at its
//job. I couldnt figure out how to do the words with the cases like tilde and toast because I would need to record weather or not the letter had a match previous in the word
// and I couldnt do it
vector<string> possibleWords(const string &guess, string &checkedguess, vector<string> &wordlist) {
    vector<string> wordsLeftThatArePossible;

    for (int i = 0; i < wordlist.size(); i++) {
        bool possibleword = true;
        string word = wordlist[i];
        //starting with a boolean value allows me to check down the line of every word until I decide weather or not it is a possible word and then add to vector... 
        //I was torn between this
        //and doing a exclusionary thing where I would remove them from a full vector. Still undecided.
        for (int c = 0; c < guess.size(); c++) {
            if (checkedguess[c] == '^') {
                if (word[c] != guess[c]) {
                    possibleword = false;  
                    
                }
            }
            else if (checkedguess[c] == '?') {
          
                if (word[c] == guess[c] || word.find(guess[c]) == string::npos) {
                    possibleword = false;  
                    
                }
            }
             else  {
                 
                 if (word.find(guess[c]) != string::npos) {

                     possibleword = false;  
                    
                }
            }
        }

        if (possibleword) {
            wordsLeftThatArePossible.push_back(word);
        }
    }

    return wordsLeftThatArePossible;
}
//Stylized guess uses escape characters and color codes to change the color of the characters. I concatenate strings here with the escape characters inside and return the 
//Stylized string
string stylizedguess(string &checkedguess){
    string styleguess;
    for(int i = 0; i< checkedguess.size(); i++){
        if(checkedguess[i] == '^'){
            styleguess += "\033[1;32m";
            styleguess += '^';
            styleguess += "\033[1;0m";
        }

        else if(checkedguess[i] == 'X'){
            styleguess += "\033[1;31m";
            styleguess += 'X';
            styleguess += "\033[1;0m";}
        else if(checkedguess[i] == '?'){
            styleguess += "\033[1;33m";
            styleguess += '?';
            styleguess += "\033[1;0m";}
    }
    return styleguess;
}