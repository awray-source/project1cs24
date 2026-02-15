// card.h
// Author: Alex Wray
// All class declarations related to defining a single card go here

#ifndef CARD_H
#define CARD_H

#include <iostream>
#include <unordered_map>
#include <compare>
#include <tuple>
#include <fstream>

using namespace std;

class Card {

 public:

    int value;
    string suit;
    string c_value;

    const unordered_map<string, int> suit_values = {
    {"c", 1}, {"d", 2}, {"s", 3}, {"h", 4}, {"", 99}
    };
    const unordered_map<string, int> c_value_values = {
    {"a", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5},
    {"6", 6}, {"7", 7}, {"8", 8}, {"9", 9}, {"10", 10},
    {"j", 11}, {"q", 12}, {"k", 13}, {"", 99}
    };
    
    Card() : Card("","") {}
    Card(const Card& c) : Card(c.suit, c.c_value) {}
    Card(string new_suit, string new_value) {
        value = 0;
        suit = new_suit;
        c_value = new_value;
        value += suit_values.at(new_suit) * 13 - 13;
        value += c_value_values.at(new_value);
        if (value == 0) {
            throw std::invalid_argument("Value cannot be zero");
        }
    }
    

    bool operator<(const Card& other) const {
        return value < other.value;
    }
    bool operator>(const Card& other) const {
        return value > other.value;
    }
    bool operator==(const Card& other) const {
        return value == other.value;
    }
};

#endif
