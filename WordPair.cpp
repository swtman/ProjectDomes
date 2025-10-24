#include "WordPair.h"
#include <iostream>
using namespace std;

WordPair::WordPair(string FirstWord, string SecondWord)
{
    this->FirstWord = FirstWord;
    this->SecondWord = SecondWord;
    Pair = FirstWord + " " + SecondWord;
    appearances = 0;
}

WordPair::WordPair(){}

void WordPair::setFirst(string FirstWord) {this->FirstWord = FirstWord;}

void WordPair::setSecond(string SecondWord) {this->FirstWord = SecondWord;}

string WordPair::getFirst() {return FirstWord;}

string WordPair::getSecond() {return SecondWord;}

string WordPair::getPair() {return Pair;}

void WordPair::setPair(string str) {Pair = str;}

void WordPair::setAppearances(int num){appearances = num;}

int WordPair::getAppearances() {return appearances;}
