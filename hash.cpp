#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>
#include "hash.h"

using namespace std;

int hash_function(string text) {
    unsigned long h = 5381UL;
    for (size_t i = 0; i < text.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(text[i]);
        // h = h * 33 + c
        h = ((h << 5) + h) + c;
    }
    
    int folded = static_cast<int>(h & 0x7fffffff);
    if (folded < 0) folded = -folded; // extra guard 
    return folded;
}
// methods 
HashTable::HashTable(int k) : k_(k) {
    // Allocate array of slot pointers and zero-init.
    slots_ = new Node*[k_];
    for (int i = 0; i < k_; ++i) {
        slots_[i] = NULL;
    }
}

HashTable::~HashTable() {
    // Delete every node in every slot then delete the slots array
    if (slots_ != NULL) {
        for (int i = 0; i < k_; ++i) {
            Node* cur = slots_[i];
            while (cur != NULL) {
                Node* nxt = cur->next;
                delete cur;
                cur = nxt;
            }
            slots_[i] = NULL;
        }
        delete [] slots_;
        slots_ = NULL;
    }
}

void HashTable::insert(const string& s) {
    // Compute index 
    int hv = hash_function(s);
    int idx = hv % k_;
    if (idx < 0) idx += k_; // safety

   
    Node* n = new Node(s);
    n->next = slots_[idx];
    slots_[idx] = n;
}

int HashTable::listLength(const Node* head) {
    int len = 0;
    const Node* cur = head;
    while (cur != NULL) {
        ++len;
        cur = cur->next;
    }
    return len;
}

void HashTable::printSlotContents(const Node* head) {
    
    const Node* cur = head;
    int first = 1;
    while (cur != NULL) {
        if (!first) {
            cout << ' ';
        }
        cout << cur->key;
        first = 0;
        cur = cur->next;
    }
}

void HashTable::printFirstFive() const {
   
    cout << "==== Printing the contents of the first 5 slots ====" << endl;
    
    for (int i = 0; i < 5; ++i) {
        cout << "Slot " << i << ": ";
        printSlotContents(slots_[i]);
        cout << endl;
    }
}

void HashTable::printLengthsAndAccumulate(double &sum, double &sumsq) const {
   
    cout << "==== Printing the slot lengths ====" << endl;

    sum = 0.0;
    sumsq = 0.0;
    for (int i = 0; i < k_; ++i) {
        int len = listLength(slots_[i]);
        cout << "Slot " << i << ": " << len << endl;
        sum += static_cast<double>(len);
        sumsq += static_cast<double>(len) * static_cast<double>(len);
    }
}
