#include "AvlTree.h"
#include <iostream>
using namespace std;


AVL *newAVL(WordPair data)
{
    AVL *node = new AVL();
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    node->counter = 1;
    return node;
}

int max(int a, int b)
{
    if(a>b)
        return a;
    return b;
}

int getHeight(AVL *N)
{
    if (N == NULL)
        return 0;
    return N->height;
}

AVL *RightRotation(AVL *y)
{
    AVL *x = y->left;
    AVL *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVL *LeftRotation(AVL *x)
{
    AVL *y = x->right;
    AVL *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

int getBalance(AVL *N)
{
    if (N == NULL)
        return 0;
    return getHeight(N->left) - getHeight(N->right);
}

AVL *insertNode(AVL *node, WordPair p)
{
    ///normal insertion like in the BST
    if (node == NULL)
        return newAVL(p);

    if(node->data.getPair() == p.getPair())
    {
        (node->counter)++;
        return node;
    }
    if (p.getPair() < node->data.getPair())
        node->left = insertNode(node->left, p);
    else if (p.getPair() > node->data.getPair())
        node->right = insertNode(node->right, p);
    else
        return node;



    ///updating the height of the node
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    ///getting the balance of the node in order to check if it's unbalanced
    int balance = getBalance(node);

    if (balance > 1)
    {
        ///Left Left Rotation
        if (p.getPair() < node->left->data.getPair())
        {
          return RightRotation(node);

        }
        ///Left Right Rotation
        else if (p.getPair() > node->left->data.getPair())
        {
          node->left = LeftRotation(node->left);
          return RightRotation(node);
        }
    }
    if (balance < -1)
    {
        ///Right Right Rotation
        if (p.getPair() > node->right->data.getPair())
        {
            return LeftRotation(node);
        }
        ///Right Left Rotation
        else if (p.getPair() < node->right->data.getPair())
        {
            node->right = RightRotation(node->right);
            return LeftRotation(node);
        }
    }
    return node;
}


int appsInAVL(AVL* root, WordPair key)
{
    if (root == NULL )
        return 0;

    ///when the pair is found the counter variable is returned
    if (root->data.getPair() == key.getPair())
        return (root->counter);


    ///checks the left sub-tree for the pair
    else if (key.getPair()< root->data.getPair())
        return appsInAVL(root->left, key);

    ///checks the right sub-tree for the pair
    else
        return appsInAVL(root->right, key);
}

void printAVL(AVL* root)
{
    if (root == NULL)
        return;

    printAVL(root->left);
    cout<<root->data.getPair()<<"("<<root->counter<<")"<<endl;
    printAVL(root->right);
}
