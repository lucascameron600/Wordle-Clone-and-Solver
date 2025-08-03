#ifndef WORDLEFUNCS_H
#define WORDLEFUNCS_H
#include <iostream>
#include <vector>
#include <string>

using namespace std;


bool validWord(const vector<string> &list, const string &guess);
string checkGuess(const string &guess, const string &wordle);
vector<string> possibleWords(const string &guess, string &checkedguess, vector<string> &wordlist);
string stylizedguess(string &checkedguess);



#endif