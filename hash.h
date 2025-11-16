
#ifndef CSE310_HASH_H
#define CSE310_HASH_H

#include <iostream>
#include <string>
#include <cmath>     
#include <iomanip>   // for setprecision 


using namespace std;


int hash_function(string text);

// Singly linked list node used for chaining

struct Node {
    string key;
    Node* next;
    Node(const string& s) : key(s), next(NULL) {}
};

//  chaining hash table 
class HashTable {
public:
    explicit HashTable(int k);   //  k slots
    ~HashTable();                // delete  nodes

    void insert(const string& s);

   
    void printFirstFive() const;


    // prints k lines and accumulates  sum of squares of lengths by reference
    void printLengthsAndAccumulate(double &sum, double &sumsq) const;

    int size() const { return k_; }

private:
    int k_;        // + of slots
    Node** slots_; 

    
    static void printSlotContents(const Node* head);
    static int listLength(const Node* head);
};

#endif 