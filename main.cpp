/*
CSE 310 Hash Function DIY Contest
Instructor: Yiran "Lawrence" Luo
Your name(s): Thomas Moukabary
Your team alias: ALIAS
*/

#include <iostream>
#include <iomanip>
#include <string>
#include "hash.h"
using namespace std;

int main() {

    int k = 0;
    int n = 0;
    string texts[500];

    // WARNING: Start of the tokenizer that loads the input from std::cin, DO NOT change this part!
    cin >> k;
    string line;
    getline(cin, line);

    while (getline(cin, line)) {
        texts[n] = line;
        n++;
    }
    // WARNING: End of the tokenizer, DO NOT change this part!

    // By this point, k is the # of slots, and n is the # of tokens to fit in
    // texts[] stores the input sequence of tokens/keys to be inserted into your hash table

    // The template is able to be compiled by running 
    //   make
    //   ./encoder < inputs/sample_input.txt
    // which puts out the placeholders only.

    // Your time to shine starts now

    // Create the hash table with k slots
    HashTable table(k);

    // Insert every token into the table
    for (int i = 0; i < n; i++) {
        if (texts[i] != "") {
            table.insert(texts[i]);
        }
    }

    // Print the first 5 slots 
    table.printFirstFive();

    // Print slot lengths n numbers for std dev
    double sum = 0.0;
    double sumsq = 0.0;
    table.printLengthsAndAccumulate(sum, sumsq);

    // pop standard deviation
    double mean = 0.0;
    double variance = 0.0;
    if (k > 0) {
        mean = sum / (double)k;
        variance = (sumsq / (double)k) - (mean * mean);
        if (variance < 0) variance = 0;
    }

    cout << "==== Printing the standard deviation =====" << endl;
    cout << fixed << setprecision(4) << sqrt(variance) << "\n";

    return 0;
}