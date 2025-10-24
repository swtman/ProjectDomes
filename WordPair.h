#ifndef WORDPAIR_H
#define WORDPAIR_H
#include <string>

using namespace std;

class WordPair
{
    public:
        /// constructor of the pair
        WordPair(string, string);
        ///empty constructor
        WordPair();

        ///setter for the first word of the pair
        void setFirst(string);

        ///setter for the second word of the pair
        void setSecond(string);

        ///getter for the first word of the pair
        string getFirst();

        ///getter for the second word of the pair
        string getSecond();

        ///getter for the word pair
        string getPair();

        ///setter for the word pair
        void setPair(string);

        ///setter for the appearances of the pair
        void setAppearances(int num);

        ///getter for the appearances of the pair
        int getAppearances();

    private:
        string FirstWord, SecondWord, Pair;
        int appearances;
};

#endif // WORDPAIR_H
