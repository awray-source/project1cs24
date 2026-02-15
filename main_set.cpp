// This file should implement the game using the std::set container class
// Do not include card_list.h in this file
#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include "card.h"

using namespace std;

int main(int argv, char** argc){

  if(argv < 3){
    cout << "Please provide 2 file names" << endl;
    return 1;
  }
  
  ifstream cardFile1 (argc[1]);
  ifstream cardFile2 (argc[2]);
  string line;

  if (cardFile1.fail() || cardFile2.fail() ){
    cout << "Could not open file " << argc[2];
    return 1;
  }


  set<Card> alice_cards;
  set<Card> bob_cards;

  //Read each file
  while (getline (cardFile1, line) && (line.length() > 0)){
    auto pos = line.find(' ');
    string suit = line.substr(0, pos);
    string c_value = line.substr(pos + 1);
    alice_cards.insert(Card(suit, c_value));
  }
  cardFile1.close();


  while (getline (cardFile2, line) && (line.length() > 0)){
    auto pos = line.find(' ');
    string suit = line.substr(0, pos);
    string c_value = line.substr(pos + 1);
    bob_cards.insert(Card(suit, c_value));
  }
  cardFile2.close();

    

    while (true) {
    Card const* foundCard = nullptr;
    for (const auto& element : alice_cards) {
      for (const auto& element2 : bob_cards) {
        if (element == element2) {
          foundCard = &element;
        }
      }
      if (foundCard) {break;}
    }
    if (foundCard) {
      cout << "Alice picked matching card ";
      cout << foundCard->suit;
      cout << " ";
      cout << foundCard->c_value;
      cout << "\n";
      alice_cards.erase(*foundCard);
      bob_cards.erase(*foundCard);
    } else {break;}

    foundCard = nullptr;
    for (auto it = bob_cards.rbegin(); it != bob_cards.rend(); ++it) {
      const auto& element = *it;
      for (const auto& element2 : alice_cards) {
        if (element == element2) {
          foundCard = &element;
        }
      }
      if (foundCard) {break;}
    }
    if (foundCard) {
      cout << "Bob picked matching card ";
      cout << foundCard->suit;
      cout << " ";
      cout << foundCard->c_value;
      cout << "\n";
      bob_cards.erase(*foundCard);
      alice_cards.erase(*foundCard);
    } else {break;}
  }

  cout << "\nAlice's cards:\n";
  for (const auto& element : alice_cards) {
      cout << element.suit;
      cout << " ";
      cout << element.c_value;
      cout << "\n";
  }
  cout << "\nBob's cards:\n";
  for (const auto& element : bob_cards) {
      cout << element.suit;
      cout << " ";
      cout << element.c_value;
      cout << "\n";
  }

  
  return 0;

}