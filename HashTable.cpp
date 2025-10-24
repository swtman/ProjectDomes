#include "HashTable.h"

HashTable::HashTable()
{
    elements = 0;
    size = 1000;
    data = new WordPair[size];
    ///we set the pairs to the empty string in order to be able to
    ///locate the available open position in the hash table
    for(int i = 0;i<size;i++)
    {
        data[i].setPair("");
    }
}

void HashTable::setSize(int num) {size = num;}

void HashTable::extendSize()
{
    ///the size of the hash table is doubled
    int newSize = size*2;
    ///a temp WordPair array is created
    WordPair* temp = new WordPair[newSize];
    for(int i =0; i<newSize;i++)
    {
        temp[i].setPair("");
    }

    ///using the hash function every pair is added to its new correct position, which has changed
    ///because we doubled the size of the hash table
    for(int i = 0;i<size;i++)
    {
        if(data[i].getPair() != "")
        {
            int newPosition = HashFunc(data[i]);
            while(temp[newPosition].getPair() != "")
            {
                newPosition = (newPosition + 1) % newSize;
            }
            temp[newPosition] = data[i];
        }
    }
    ///then we copy the temp hash table to the data hash table
    delete[] data;
    data = temp;
    setSize(newSize);
}

bool HashTable::addPair(WordPair &p)
{
    ///searches the Hash Table to check if the pair already exists
    ///if it exists its appearances are increased by one, otherwise it gets added into the Hash Table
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
        ///if the hash table is full then it is extended
        if(elements >= size)
            extendSize();


        ///we find the correct position for the insertion of the pair
        int position = HashFunc(p);
        while(data[position].getPair() != "")
        {
            position = (position + 1) % size;
        }

        data[position] = p;
        data[position].setAppearances(data[position].getAppearances() + 1);
        elements +=1;
        return true;
    }
}
///the hashing function calculates the correct position the pair must occupy in the hash table
int HashTable::HashFunc(WordPair p)
{
    ///counting the total value of the pair(according to the ASCII table value of every letter)
    int sum = 0;
    for(int i = 0;i<p.getPair().length();i++)
    {
        sum = sum + int(p.getPair()[i]);
    }
    ///then we divide the total value of the pair with the size of the table
    ///and the remainder is its position in the hash table
    return (sum % size);
}

int HashTable::Search(WordPair key)
{
    ///we find the hash index for given pair
    int index = HashFunc(key);
    int counter = 0;

    while (data[index].getPair() != "" && counter<size)
    {

        counter++;
       ///if the given pair is found its appearances are returned
        if (data[index].getPair() == key.getPair())
            return data[index].getAppearances();

        index = (index + 1) % size;
    }

    ///if not found -1 is returned
    ///(given the fact that every pair exists for sure in the table this case is unlikely to happen)
    return -1;
}
