#ifndef SORTEDARRAY_H
#define SORTEDARRAY_H
#include "WordPair.h"


class SortedArray
{
    public:
        ///constructor for the sorted array
        SortedArray(int);

        ///setter for the size of the sorted array
        void setSize(int);

        ///function to add a WordPair object in the array
        bool addPair(WordPair &, int);

        ///function to extend the size of the array
        void extendSize();

        ///function that finds the position of the pair in the shorted array
        int BinarySearch(WordPair , int, int);

        ///function that prints the array
        void print();


    private:
        int size;
        WordPair *data;
};

#endif // SORTEDARRAY_H
