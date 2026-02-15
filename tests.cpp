
#include <iostream>
#include <fstream>
#include <string>
#include "card.h"
#include "card_list.h"
//#include "main.cpp"
#include <cassert>


int main(int argv, char** argc){
    CardBST cards;
    CardBST cards2;

    cout << "starting\n";

    cout << Card("c", "a").value; cout << " ";
    cout << Card("c", "a").suit; cout << " ";
    cout << Card("c", "2").value; cout << " ";
    cout << Card("c", "3").value; cout << " ";
    cout << Card("c", "4").value; cout << " ";
    cout << Card("c", "5").value; cout << " ";
    cout << Card("c", "6").value; cout << " ";
    cout << Card("c", "7").value; cout << " ";
    cout << Card("c", "8").value; cout << " ";
    cout << Card("c", "9").value; cout << " ";
    cout << Card("c", "10").value; cout << " ";
    cout << Card("c", "j").value; cout << " ";
    cout << Card("c", "q").value; cout << " ";
    cout << Card("c", "k").value; cout << " ";
    cout << Card("d", "a").value; cout << " ";
    cout << Card("d", "2").value; cout << " ";
    cout << Card("d", "3").value; cout << " ";
    cout << Card("d", "4").value; cout << " ";
    cout << Card("d", "5").value; cout << " ";
    cout << Card("d", "6").value; cout << " ";
    cout << Card("d", "7").value; cout << " ";
    cout << Card("d", "8").value; cout << " ";
    cout << Card("d", "9").value; cout << " ";
    cout << Card("d", "10").value; cout << " ";
    cout << Card("d", "j").value; cout << " ";
    cout << Card("d", "q").value; cout << " ";
    cout << Card("d", "k").value; cout << " ";
    cout << Card("s", "a").value; cout << " ";
    cout << Card("h", "a").value; cout << " ";
    cout << Card("c", "a").value; cout << " ";
    cout << "\n";

    cards.printPreOrder(); cout << "\n";

    cout << "inserting\n";

    cout << cards.insert(Card("c", "a")); cout << "\n";
    cout << cards.insert(Card("h", "j")); cout << "\n";
    cout << cards.insert(Card("c", "k")); cout << "\n";
    cout << cards.insert(Card("c", "2")); cout << "\n";
    cout << cards.insert(Card("c", "10")); cout << "\n";
    cout << cards.insert(Card("s", "k")); cout << "\n";
    cout << cards.insert(Card("s", "k")); cout << "\n";
    cout << cards.insert(Card("c", "5")); cout << "\n";
    cout << cards.insert(Card("h", "10")); cout << "\n";
    cout << cards.insert(Card("h", "7")); cout << "\n";
    cout << cards.insert(Card("h", "k")); cout << "\n";

    cout << "inserted\n";

    cout << cards.sum(); cout << " ";
    cout << cards.count(); cout << "\n";
    cards.printPreOrder(); cout << "\n";
    cards.printInOrder(); cout << "\n";

    cout << "removing\n";

    cards.remove(Card("c", "a"));
    cards.remove(Card("h", "j"));
    cards.remove(Card("c", "2"));
    cards.remove(Card("c", "2"));

    cout << "itterating\n";

    cards.printInOrder(); cout << "\n";

    for (auto element : cards) {
        cout << element.value;
        cout << "\n";
        cards2.insert(element);
    }

    cout << "part 2\n";

    cards.printInOrder(); cout << "\n";

    for (auto it = cards.rbegin(); it != cards.rend(); ++it) {
        cout << it->value;
        cout << "\n";
    }

    cout << "assert1\n";
    auto it = cards.begin();
    auto it2 = cards.begin();

    cout << it->value;
    ++it2;
    cout << it2->value;
    cout << "\n";
    assert(it < it2);

    cout << "assert2\n";
    auto it3 = cards.rbegin();
    auto it4 = cards.rbegin();
    
    cout << it3->value;
    ++it4;
    cout << it4->value;
    cout << "\n";
    assert(it3->value > it4->value);

    cout << "playGame\n";
    playGame(cards, cards2);

    for (auto element : cards) {
        cards2.remove(element);
    }
    
    cout << "playGameOneEmptyHand\n";
    playGame(cards, cards2);

    cards2.insert(Card("s", "6"));
    cards2.insert(Card("s", "7"));

    cout << "playNonGame\n";
    playGame(cards, cards2);
}