#ifndef HASHTABLE_H
#define HASHTABLE_H
#include "WordPair.h"
#include <iostream>
#include <cstring>

using namespace std;

class HashTable
{

    public:
        ///constructor of the Hash Table
        HashTable();

        ///function to add a WordPair object in the Hash Table
        bool addPair(WordPair &p);

        ///function to extend the size of the Hash Table
        void extendSize();

        /// setter for the size of the Hash Table
        void setSize(int);

        ///hash function for the insertion of the pairs into the Hash Table
        int HashFunc(WordPair);

        ///function which performs the search in the Hash Table
        int Search(WordPair);




    private:
        WordPair* data;
        int size;
        ///the number of pairs added in the Hash Table
        int elements;

};

#endif // HASHTABLE_H
