#include <iostream>
#include <fstream>
#include <ctime>
#include <time.h>
#include <cstring>
#include <cctype>
#include "TextEditor.h"
#include "WordPair.h"
#include "UnsortedArray.h"
#include "SortedArray.h"
#include "BinarySearchTree.h"
#include "AvlTree.h"
#include "HashTable.h"

#define RANDOM_PAIRS 1000

using namespace std;


int main()
{
    ///declaration of variables used in each data structure

    ///the words the pair is made of
    string w1, w2;
    ///number of pairs read
    int counter;

    ///variable to count the needed time for the construction of each data structure
    clock_t time_req;
    ///variable to count the needed time for the search in each data structure
    clock_t search_time_req;

    ///the name of the file which contains the text for tests
    string filename = "input.txt";

    ifstream f;
    ofstream o;
/*****************************UNSORTED ARRAY****************************/

    //cout<<"Unsorted Array\n";
    ///number of pairs read
    counter = 0;

    ///variable to calculate the time needed for the construction of the unsorted array
    time_req = clock();

    ///construction of the unsorted array
    UnsortedArray t1(1);

    ///reading of the pairs for the unsorted array
    f.open(filename);
    if(f.is_open())
    {
        f>>w1;
        while(!f.eof() && f>>w2)
        {
            WordPair p1(RemovePunctuation(w1), RemovePunctuation(w2));
            ///the addPair function is boolean in order to secure every unique pair
            ///is added only once in the unsorted array(and every other data structure as we see later in the implementation of the program)
            bool added = t1.addPair(p1,counter);
            if(added)
            {
                counter+=1;
                t1.extendSize();
            }
            w1=w2;
        }
        f.close();
    }
    time_req = clock() - time_req;

    ///prints the unsorted array
    //t1.print();

    ///Random Pair generator
    ///array of randoms pairs
    WordPair RandomPairs[RANDOM_PAIRS];
    srand(time(NULL));
    int randomindex;
    for(int i=0;i<RANDOM_PAIRS;i++)
    {
        ///randomly chooses index in array
        randomindex = rand() % counter;

        ///generates the RandomPairs array which will also be used for the search in the rest data structures
        RandomPairs[i] = t1.getPairAtPos(randomindex);
    }

    ///printing the results in the output.txt file
    o.open("output.txt");
    if (!o.is_open())
    {
        cerr << "Could not open file" << endl;
    }
    else
    {
        o<<"----------UNSORTED ARRAY----------"<<endl<<endl;

        o<< "Time required for the construction of the unsorted array: " <<(float)time_req/CLOCKS_PER_SEC<<" seconds"<< endl;


        o<< "\nSearch results:" << endl;

        ///variable to calculate the time needed for the search in the unsorted array
        search_time_req = clock();
        ///searches the unsorted array to find the random pair
        ///and prints its appearances in the output file
        for(int i = 0;i<RANDOM_PAIRS;i++)
        {
            int apps = t1.SequentialSearch(RandomPairs[i]);
            o<<RandomPairs[i].getPair()<<" appears "<<apps<<" times"<<endl;
        }
        search_time_req = clock() - search_time_req;

        o<< "\nTime required for the search in the unsorted array: " <<(float)search_time_req/CLOCKS_PER_SEC<<" seconds"<< endl;
        o.close();
    }


/*****************************SORTED ARRAY***************************/

    //cout<<"Sorted Array\n";
    ///number of pairs read
    counter = 0;
    ///variable to calculate the time needed for the construction of the sorted array
    time_req = clock();

    ///construction of the sorted array
    SortedArray t2(1);
    ///reading of the pairs for the sorted array
    f.open(filename);
    if(f.is_open())
    {
        f>>w1;
        while(!f.eof() && f>>w2)
        {
            WordPair p1(RemovePunctuation(w1), RemovePunctuation(w2));
            bool added = t2.addPair(p1,counter);
            if(added)
            {
                counter+=1;
                t2.extendSize();
            }
            w1=w2;
        }
        f.close();
    }
    time_req = clock() - time_req;

    ///prints the sorted array
    //t2.print();

    ///printing the results in the output.txt file
    o.open("output.txt",ios::out | ios::app);
    if (!o.is_open())
    {
        cerr << "Could not open file" << endl;
    }
    else
    {
        o<<"\n----------SORTED ARRAY----------"<<endl<<endl;

        o<< "Time required for the construction of the sorted array: " <<(float)time_req/CLOCKS_PER_SEC<<" seconds"<< endl;



        o<< "\nSearch results:" << endl;
        search_time_req = clock();
        ///searches the sorted array to find the random pair
        ///and prints its appearances in the output file
        for(int i = 0;i<RANDOM_PAIRS;i++)
        {
            int apps = t2.BinarySearch(RandomPairs[i], 0, counter);
            o<<RandomPairs[i].getPair()<<" appears "<<apps<<" times"<<endl;
        }
        search_time_req = clock() - search_time_req;
        o<< "\nTime required for the search in the sorted array: " <<(float)search_time_req/CLOCKS_PER_SEC<<" seconds"<< endl;

        o.close();
    }

/*****************************BINARY SEARCH TREE***************************/

    //cout<<"BST\n";
    ///number of pairs read
    counter = 0;
    ///variable to calculate the time needed for the construction of the binary search tree
    time_req = clock();

    ///construction of the binary search tree
    BinarySearchTree *root = NULL;

    ///reading of the pairs for the binary search tree
    f.open(filename);
    if(f.is_open())
    {
        f>>w1;
        while(!f.eof() && f>>w2)
        {
            WordPair p1(RemovePunctuation(w1), RemovePunctuation(w2));
            root = Insert(root, p1);
            w1=w2;
        }
        f.close();
    }
    time_req = clock() - time_req;


    ///printing the results in the output.txt file
    o.open("output.txt",ios::out | ios::app);
    if (!o.is_open())
    {
        cerr << "Could not open file" << endl;
    }
    else
    {
        o<<"\n----------BINARY SEARCH TREE----------"<<endl<<endl;

        o<< "Time required for the construction of the binary search tree: " <<(float)time_req/CLOCKS_PER_SEC<<" seconds"<< endl;


        o<< "\nSearch results:" << endl;
        ///variable to calculate the time need for the search in the binary search tree
        search_time_req = clock();
        for(int i = 0;i<RANDOM_PAIRS;i++)
        {
            int apps = appsInBST(root, RandomPairs[i]);
            o<<RandomPairs[i].getPair()<<" appears "<<apps<<" times"<<endl;
        }
        search_time_req = clock() - search_time_req;
        o<< "\nTime required for the search in the binary search tree: " <<(float)search_time_req/CLOCKS_PER_SEC<<" seconds"<< endl;

        o.close();
    }

/*****************************AVL TREE***************************/

    //cout<<"AVL\n";
    ///number of pairs read
    counter = 0;
    ///variable to calculate the time needed for the construction of the AVL tree
    time_req = clock();

    ///construction of AVL tree
    AVL *root1 = NULL;

    ///reading of the pairs for the AVL tree
    f.open(filename);
    if(f.is_open())
    {
        f>>w1;
        while(!f.eof() && f>>w2)
        {
            WordPair p1(RemovePunctuation(w1), RemovePunctuation(w2));
            root1 = insertNode(root1, p1);
            w1=w2;
        }
        f.close();
    }
    time_req = clock() - time_req;

    ///prints the AVL tree
    //printAVL(root1);

    ///printing the results in the output.txt file
    o.open("output.txt",ios::out | ios::app);
    if (!o.is_open())
    {
        cerr << "Could not open file" << endl;
    }
    else
    {
        o<<"\n----------AVL TREE----------"<<endl<<endl;

        o<< "Time required for the construction of the AVL tree: " <<(float)time_req/CLOCKS_PER_SEC<<" seconds"<< endl;

        o<< "\nSearch results:" << endl;
        ///variable to calculate the time need for the search in the AVL tree
        search_time_req = clock();
        for(int i = 0;i<RANDOM_PAIRS;i++)
        {
            int apps = appsInAVL(root1, RandomPairs[i]);
            o<<RandomPairs[i].getPair()<<" appears "<<apps<<" times"<<endl;
        }
        search_time_req = clock() - search_time_req;
        o<< "\nTime required for the search in the AVL tree: " <<(float)search_time_req/CLOCKS_PER_SEC<<" seconds"<< endl;

        o.close();
    }


/*****************************HASH TABLE***************************/
    //cout<<"Hash Table\n";
    ///number of pairs read
    counter = 0;
    ///variable to calculate the time needed for the construction of the hash table
    time_req = clock();

    ///construction of the Hash Table
    HashTable table;

    ///reading of the pairs for the Hash Table
    f.open(filename);
    if(f.is_open())
    {
        f>>w1;
        while(!f.eof() && f>>w2)
        {
            WordPair p1(RemovePunctuation(w1), RemovePunctuation(w2));
            bool added = table.addPair(p1);
            if(added)
                counter++;
            w1=w2;
        }
        f.close();
    }
    time_req = clock() - time_req;



    ///printing the results in the output.txt file
    o.open("output.txt",ios::out | ios::app);
    if (!o.is_open())
    {
        cerr << "Could not open file" << endl;
    }
    else
    {
        o<<"\n----------HASH TABLE----------"<<endl<<endl;

        o<< "Time required for the construction of the hash table: " <<(float)time_req/CLOCKS_PER_SEC<<" seconds"<< endl;


        o<< "\nSearch results:" << endl;

        ///variable to calculate the time needed for the search of the pairs in the hash table
        search_time_req = clock();
        ///searches the hash table to find the random pair
        ///and prints its appearances in the output file
        for(int i = 0;i<RANDOM_PAIRS;i++)
        {
            int apps = table.Search(RandomPairs[i]);
            o<<RandomPairs[i].getPair()<<" appears "<<apps<<" times"<<endl;
        }
        search_time_req = clock() - search_time_req;

        o<< "\nTime required for the search in the hash table: " <<(float)search_time_req/CLOCKS_PER_SEC<<" seconds"<< endl;
        o.close();
    }


    return 0;

}///end of main

