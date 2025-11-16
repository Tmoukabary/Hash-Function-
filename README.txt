Names: Thomas Moukabary
Team alias: ALIAS

This program builds a basic hash table that stores words using chaining. It first reads how many slots 
there are (k) and then loads a list of words from the input. Each word gets sent to a slot based on a 
hash function I wrote (a simple djb2-style hash that gives the same result every time). Every slot is 
a linked list, so if two words land in the same spot they just get chained together. The program then 
prints the contents of the first five slots, how many items are in each slot, and the 
standard deviation of those slot lengths to show how evenly the words were spread out. 
