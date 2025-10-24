#include "SortedArray.h"
#include <iostream>
using namespace std;

SortedArray::SortedArray(int dummy)
{
    size = 1;
    data = new WordPair[size];

}

void SortedArray::setSize(int num) {size = num;}

void SortedArray::extendSize()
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


void SortedArray::print()
{
    cout<<"The Sorted Array\n"<<endl;
    for(int i = 0;i<size;i++)
    {
        cout<<data[i].getPair()<<endl;
    }
}

int SortedArray::BinarySearch(WordPair key, int first, int last)
{
    int mid;
    while (first <= last)
    {
        mid = (last + first) / 2;
        if(key.getPair() == data[mid].getPair())
        {
            return data[mid].getAppearances();
        }

        else if(key.getPair() < data[mid].getPair())
            last = mid - 1;

        else if(key.getPair() > data[mid].getPair())
            first = mid + 1;

    }
    return -1;
}


bool SortedArray::addPair(WordPair &p, int position)
{
    ///searches the unsorted array to check if the pair already exists
    ///if it exists its appearances are increased by one, otherwise it gets added into the unsorted array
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

    ///if the WordPair object is the first to be added it is placed directly into the first position of the array
    if(exists == false && position == 0)
    {
        data[position] = p;
        data[position].setAppearances(data[position].getAppearances() + 1);
        return true;
    }
    ///but if it is not the first, the correct position it should be added is found and then the WordPair objects
    ///after it are moved one position to the right in the array and after this it is placed in the correct position in the array
    ///ensuring the array stays sorted after every addition of a WordPair object
    else if(exists == false && position != 0)
    {
        ///we set the index at the last position of the array
        int index = size - 1;
        bool stop = false;
        ///then we compare the WordPair objects currently in the array and when a "bigger" object(than the one we are about to insert)
        ///is found we set the index to the position of this "bigger" WordPair object
        for(int i = 0;i<size && !stop;i++)
        {
            if(data[i].getPair() > p.getPair())
            {
                index = i;
                stop =  true;
            }
        }

        ///afterwards we adjust the positions of the objects into the array in order it remains sorted
        for(int i = size - 1;i>index;i--)
        {
            data[i] = data[i-1];
        }

        ///and finally we insert the current WordPair object in its correct position in the array
        data[index] = p;
        data[index].setAppearances(data[index].getAppearances() + 1);
        return true;
    }
}
