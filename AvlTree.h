#ifndef AVLTREE_H
#define AVLTREE_H
#include "WordPair.h"
#include <iostream>

using namespace std;

///class which describes every node of the AVL tree
class AVL
{
   public:
        WordPair data;
        AVL *left;
        AVL *right;
        int height;
        ///variable to count the appearances of a pair that has already been added in the AVL Tree
        int counter;
};

    ///Helping function that returns the biggest between two int numbers
    int max(int, int);

    /// Getter for the node's height
    int getHeight(AVL *);

    /// New AVL node creation
    AVL *newAVL(WordPair);

    /// Rotate right
    AVL *RightRotation(AVL *);

    /// Rotate left
    AVL *LeftRotation(AVL *);

    /// Get the balance factor of each AVL node
    int getBalance(AVL *);

    /// Insert a pair in a node of the AVL tree
    AVL *insertNode(AVL *, WordPair );

    ///function that returns the appearances of the pair,if found in the AVL tree
    int appsInAVL(AVL *, WordPair);

    void printAVL(AVL *);

#endif // AVLTREE_H
