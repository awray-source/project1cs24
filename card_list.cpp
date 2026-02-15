// card_list.cpp
// Author: Alex Wray
// Implementation of the classes defined in card_list.h

#include "card_list.h"
#include <iostream>
#include "card.h"

using std::cout;

// constructor sets up empty tree
CardBST::CardBST() { 
    root = nullptr;
}

// destructor deletes all nodes
CardBST::~CardBST() {
    clear(root);
    root = nullptr;
}

// recursive helper for destructor
void CardBST::clear(Node *n) {
    if (n == nullptr) {return;}
    if (n->left) {
        clear(n->left);
        n->left = nullptr;
    }
    if (n->right) {
        clear(n->right);
        n->right = nullptr;
    }
    n->parent = nullptr;
    delete n;
    n = nullptr;
}

// insert value in tree; return false if duplicate
bool CardBST::insert(Card value) {
    if (root == nullptr) {
        root = new Node(value);
        return true;
    }
    return insert(value, root);
}

// recursive helper for insert (assumes n is never 0)
bool CardBST::insert(Card value, Node *n) {
    if (value == n->info) {
        return false;
    }
    if (value < n->info) {
        if (n->left) {
            return insert(value, n->left);
        }
        else {
            n->left = new Node(value);
            n->left->parent = n;
            return true;
        }
    }
    else {
        if (n->right) {
            return insert(value, n->right);
        }
        else {
            n->right = new Node(value);
            n->right->parent = n;
            return true;
        }
    }
}

// print tree data pre-order
void CardBST::printPreOrder() const {
    printPreOrder(root);
    //cout << endl;
}

// recursive helper for printPreOrder()
void CardBST::printPreOrder(Node *n) const {
    if (n == nullptr) {return;}
    cout << n->info.value << " ";
    printPreOrder(n->left);
    printPreOrder(n->right);
}

// print tree data in-order, with helper
void CardBST::printInOrder() const {
    printInOrder(root);
    //cout << endl;
}
void CardBST::printInOrder(Node *n) const {
    if (n == nullptr) {return;}
    printInOrder(n->left);
    cout << n->info.value << " ";
    printInOrder(n->right);
}

// prints tree data post-order, with helper
void CardBST::printPostOrder() const {
    printPostOrder(root);
    //cout << endl;
}

void CardBST::printPostOrder(Node *n) const {
    if (n == nullptr) {return;}
    printPostOrder(n->left);
    printPostOrder(n->right);
    cout << n->info.value << " ";
}

// return sum of values in tree
int CardBST::sum() const {
    if (root == nullptr) {return 0;}
    return sum(root);
}

// recursive helper for sum
int CardBST::sum(Node *n) const {
    int c = n->info.value;
    if (n->left) {
        c += sum(n->left);
    }
    if (n->right) {
        c += sum(n->right);
    }
    return c;
}

// return count of values
int CardBST::count() const {
    if (root == nullptr) {return 0;}
    return count(root);
}

// recursive helper for count
int CardBST::count(Node *n) const {
    int c = 1;
    if (n->left) {
        c += count(n->left);
    }
    if (n->right) {
        c += count(n->right);
    }
    return c;
}

// returns the node for a given value or NULL if none exists
// Parameters:
// int value: the value to be found
// Node* n: the node to start with (for a recursive call)
// Whenever you call this method from somewhere else, pass it
// the root node as "n"
CardBST::Node* CardBST::getNodeFor(Card value, Node* n) const{
    if (n == nullptr) {return nullptr;}
    if (value == n->info) {return n;}
    else if (value < n->info) {
        return getNodeFor(value, n->left);
    }
    else {
        return getNodeFor(value, n->right);
    }
}

// returns true if value is in the tree; false if not
bool CardBST::contains(Card value) const {
    return getNodeFor(value, root) != nullptr;
}

// returns the Node containing the predecessor of the given value
CardBST::Node* CardBST::getPredecessorNode(Card value) const{
    Node* n = root;
    Node* maxLess = nullptr;
    bool found = false;
    while (n != nullptr) {
        if (n->info < value) {
            //if (maxLess == nullptr || maxLess->info < n->info) {}
            maxLess = n;
            n = n->right;
            
        }
        else {
            if (n->info == value) {found = true;}
            n = n->left;
        }
    }
    if (!found) {return nullptr;}
    return maxLess;
}

// returns the predecessor value of the given value or 0 if there is none
Card CardBST::getPredecessor(Card value) const{
    Node* curr = getPredecessorNode(value);
    if (curr) {
        return curr->info;
    }
    return Card();
}

// returns the Node containing the successor of the given value
CardBST::Node* CardBST::getSuccessorNode(Card value) const{
    Node* n = root;
    Node* minGreater = nullptr;
    bool found = false;
    while (n != nullptr) {
        if (n->info > value) {
            //if (minGreater == nullptr || minGreater->info > n->info) {}
            minGreater = n;
            n = n->left;
        }
        else {
            if (n->info == value) {found = true;}
            n = n->right;
        }
    }
    if (!found) {return nullptr;}
    return minGreater;
}

// returns the successor value of the given value or 0 if there is none
Card CardBST::getSuccessor(Card value) const{
    Node* curr = getSuccessorNode(value);
    if (curr) {
        return curr->info;
    }
    return Card();
}

// deletes the Node containing the given value from the tree
// returns true if the node exist and was deleted or false if the node does not exist
bool CardBST::remove(Card value){

    Node* n = getNodeFor(value, root);

    if (!n) {
        return false;
    }

    //joins left and right children into one tree, next

    Node* nextNode = nullptr;
    if (n->right == nullptr) {
        nextNode = n->left;
    } else {
        nextNode = n->right;
        if (n->left) {
            Node* curr = nextNode;
            while (curr->left) {
                curr = curr->left;
            }
            curr->left = n->left;
            curr->left->parent = curr;
    } }
    
    n->right = nullptr;
    n->left = nullptr;

    //links parents to nextNode
    if (n->parent) {
        if (n->parent->left == n) {
            n->parent->left = nextNode;
        }
        else{
            n->parent->right = nextNode;
        }   
    } else {
        root = nextNode;
    }
    if (nextNode) {
        nextNode->parent = n->parent;
    }
    n->parent = nullptr;
    delete n;
    n = nullptr;

    return true;
}

void CardBST::testScan() {
   testScanHelper(root);
}

void CardBST::testScanHelper(Node *n) {

    if (n==nullptr) {return;}

    testScanHelper(n->left);

    cout << "  info is: " << n->info.value << "\n";
    if (n->left) {
        cout << "  left child is: " << n->left->info.value << "\n"; 
    } else {
        cout << "  left child is: " << "nullptr" << "\n"; 
    }
    if (n->right) {
        cout << "  right child is: " << n->right->info.value << "\n";
    } else {
        cout << "  right child is: " << "nullptr" << "\n";
    }
    if (n->parent) {
        cout << "  parent is: " << n->parent->info.value << "\n";
    } else {
        cout << "  parent is: " << "nullptr" << "\n";
    }

    cout << endl;

    testScanHelper(n->right);
}

void playGame(CardBST alice_cards, CardBST bob_cards) {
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
      
      bob_cards.remove(*foundCard);
      alice_cards.remove(*foundCard);
      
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

      alice_cards.remove(*foundCard);
      bob_cards.remove(*foundCard);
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
}