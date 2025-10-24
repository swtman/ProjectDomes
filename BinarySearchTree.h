#ifndef BINARYSEARCHTREE_H
#define BINARYSEARCHTREE_H
#include "WordPair.h"

///class which describes every Binary Search Tree node
class BinarySearchTree
{
    public:

        WordPair data;
        BinarySearchTree *left;
        BinarySearchTree *right;
        ///variable to count the appearances of a pair that has already been added in the Binary Search Tree
        ///(it counts the times we attempt to insert a pair in the BST )
        int counter;

};

///function that inserts the word pair in the BST
BinarySearchTree* Insert(BinarySearchTree *, WordPair);

///function that traverses the tree
void Inorder(BinarySearchTree *);

///function that returns the appearances of the pair,if found in the BST
int appsInBST(BinarySearchTree*, WordPair);

#endif // BINARYSEARCHTREE_H
