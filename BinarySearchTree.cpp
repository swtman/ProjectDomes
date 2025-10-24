#include "BinarySearchTree.h"
#include <iostream>

using namespace std;

BinarySearchTree* newBST(WordPair p)
{
    BinarySearchTree *BST = new BinarySearchTree();

    BST->data = p;
    BST->left = NULL;
    BST->right = NULL;
    BST->counter = 1;

    return BST;
}

BinarySearchTree* Insert(BinarySearchTree* root, WordPair p)
{
    if(root == NULL)
        return newBST(p);

    ///if the pair already exist in the Binary Search Tree
    ///its counter increases by one and the function returns
    if(root->data.getPair() == p.getPair())
    {
        (root->counter)+=1;
        return root;
    }

    ///otherwise, its added into the Binary Search Tree
    if(p.getPair()< root->data.getPair())
        root->left = Insert(root->left, p);

    else if(p.getPair() > root->data.getPair())
        root->right = Insert(root->right, p);

    return root;

}

void Inorder(BinarySearchTree* root)
{
    if (root == NULL)
        return;

    Inorder(root->left);
    cout<<root->data.getPair()<<"("<<root->counter<<")"<<endl;
    Inorder(root->right);
}

int appsInBST(BinarySearchTree* root, WordPair key)
{
    if (root == NULL )
        return 0;

    ///when the pair is found the counter variable is returned
    if (root->data.getPair() == key.getPair())
        return (root->counter);


    ///checks the left sub-tree for the pair
    else if (key.getPair()< root->data.getPair())
        return appsInBST(root->left, key);

    ///checks the right sub-tree for the pair
    else
        return appsInBST(root->right, key);

}
