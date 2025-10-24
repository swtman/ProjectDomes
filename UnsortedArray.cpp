#include "UnsortedArray.h"
#include <iostream>
using namespace std;

UnsortedArray::UnsortedArray(int dummy)
{
    size = 1;
    data = new WordPair[size];

}

void UnsortedArray::setSize(int num) {size = num;}

void UnsortedArray::extendSize()
{
    int newSize = size + 1;
    WordPair* temp = new WordPair[newSize];
    for(int i =0; i<size;i++)
    {
        temp[i]= data[i];
    }
    delete[] data;
    data = temp;
    setSize(newSize);
}

///searches the unsorted array to check if the pair already exists
///if it exists its appearances are increased by one, otherwise it gets added into the unsorted array
bool UnsortedArray::addPair(WordPair &p, int position)
{
    bool exists = false;
    for(int i = 0;i<size;i++)
    {
        if(p.getPair() == data[i].getPair())
        {
            data[i].setAppearances(data[i].getAppearances() + 1);
            exists = true;
            return false;
        }
    }

    if(exists == false)
    {
        data[position] = p;
        data[position].setAppearances(data[position].getAppearances() + 1);
        return true;
    }
    //cout<<data[position-1].getPair()<<endl;
}

WordPair UnsortedArray::getPairAtPos(int pos)
{
    return data[pos];
}

int UnsortedArray::SequentialSearch(WordPair &key)
{
    for(int i = 0;i<size;i++)
    {
        if(key.getPair() == data[i].getPair())
            return data[i].getAppearances();
    }
    return 0;

}

void UnsortedArray::print()
{
    cout<<"The Unsorted Array\n"<<endl;
    for(int i = 0;i<size;i++)
    {
        cout<<data[i].getPair()<<endl;
    }
}
