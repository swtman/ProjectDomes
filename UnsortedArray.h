#ifndef UNSORTEDARRAY_H
#define UNSORTEDARRAY_H
#include "WordPair.h"

class UnsortedArray
{
    public:
        ///constructor for the unsorted array
        UnsortedArray(int);

        /// setter for the size of the unsorted array
        void setSize(int);

        ///function to add a WordPair object in the array
        bool addPair(WordPair &p, int);

        ///function that returns the pair in the position of the array which variable pos indicates
        ///(this function is used to create the RandomPairs array which is used to perform the searches in each data structure)
        WordPair getPairAtPos(int pos);

        ///function to extend the size of the array
        void extendSize();

        ///function that prints the array
        void print();

        ///function that searches the appearances of the pair in the unsorted array
        int SequentialSearch(WordPair &);

    private:
        int size;
        WordPair *data;
};

#endif // UNSORTEDARRAY_H
