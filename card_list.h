// card_list.h
// Author: Alex Wray
// All class declarations related to defining a BST that represents a player's hand

#ifndef CARD_LIST_H
#define CARD_LIST_H

#include <iostream>
#include "card.h"

using namespace std;

class CardBST {

 private:

    struct Node {
	Card info;
	Node *left, *right, *parent;
	// useful constructor:
    Node(Card v) : info(v), left(0), right(0), parent(0) { }
    };

    // just one instance variable (pointer to root node):
    Node *root;

    // recursive utility functions for use by public methods above
    Node* getNodeFor(Card value, Node* n) const; // IMPLEMENT THIS FIRST: returns the node for a given value or NULL if none exists
    void clear(Node *n); // for destructor
    bool insert(Card value, Node *n); // note overloading names for simplicity
    void printPreOrder(Node *n) const;
    void printInOrder(Node *n) const;
    void printPostOrder(Node *n) const;
    int sum(Node *n) const;
    int count(Node *n) const;

    // these should be used by getPredecessor and getSuccessor, and ONE of them should be used by remove
    Node* getSuccessorNode(Card value) const;   // returns the Node containing the successor of the given value
    Node* getPredecessorNode(Card value) const; // returns the Node containing the predecessor of the given value 

    void testScanHelper(Node *n);

    void copyTree(Node* n, Node* parent) {
        if (n) {
            insert(n->info);
            copyTree(n->left, n);
            copyTree(n->right, n);
        }
    }

 public:
    // ctor, dtor, insert and one print method already done in intbst.cpp:
    ~CardBST();                   // constructor
    CardBST();                  // destructor

    // Copy constructor
    CardBST(const CardBST& other) {
        root = nullptr;
        copyTree(other.root, nullptr);
    }

    // Assignment operator
    CardBST& operator=(const CardBST& other) {
        if (this != &other) {
            clear(root); // Delete current tree
            copyTree(other.root, nullptr);
        }
        return *this;
    }

    bool insert(Card value);     // insert value; return false if duplicate
    void printPreOrder() const; // prints tree data pre-order to cout

    // 8 METHODS YOU MUST IMPLEMENT in intbst.cpp:
    void printInOrder() const;       // print tree data in-order to cout
    void printPostOrder() const;     // print tree data post-order to cout
    int sum() const;                 // sum of all values
    int count() const;               // count of values
    bool contains(Card value) const;  // true if value is in tree

    // THESE ARE HARDER! DO THESE LAST
    Card getPredecessor(Card value) const;       // returns the predecessor value of the given value or 0 if there is none
    Card getSuccessor(Card value) const;         // returns the successor value of the given value or 0 if there is none
    bool remove(Card value);                    // deletes the Node containing the given value from the tree

    void testScan();

    class iterator {

        CardBST::Node* current;
        const CardBST* tree;
        
     public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = Card;
        using difference_type = ptrdiff_t;
        using pointer = const Card*;
        using reference = const Card&;

        iterator(Node* n, const CardBST* t) : current(n), tree(t) {}

        reference operator*() const { return current->info; }
        pointer operator->() const { return &current->info; }

        iterator& operator++() {
        if (current) {
            current = tree->getSuccessorNode(current->info);
        } else {
            current = tree->root;
            if (current) {
                while (current->left) {
                    current = current->left;
                }
            }
        }
        return *this;
        }

        iterator& operator--() {
        if (current) {
            current = tree->getPredecessorNode(current->info);
        } else {
            current = tree->root;
            if (current) {
                while (current->right) {
                    current = current->right;
                }
            }
        }
        return *this;
        }

        bool operator==(const iterator& other) const { return current == other.current; }
        bool operator!=(const iterator& other) const { return !(*this == other); }
        bool operator>(const iterator& other) const { return ((*this)->value > other->value); }
        bool operator<(const iterator& other) const { return ((*this)->value < other->value); }
    };  
    
iterator begin() const {
    Node* leftmost = root;
    if (leftmost) {
        while (leftmost->left) {
            leftmost = leftmost->left;
        }
    }
    return iterator(leftmost, this);
}

iterator end() const {
    return iterator(nullptr, this);
}

using reverse_iterator = std::reverse_iterator<iterator>;

reverse_iterator rbegin() const {
    return reverse_iterator(end());
}

reverse_iterator rend() const {
    return reverse_iterator(begin());
}   

};

void playGame(CardBST alice_cards, CardBST bob_cards);

#endif
