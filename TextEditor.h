#include <cstring>
#include <cctype>

using namespace std;

///function which removes punctuation and turns uppercase to lowercase
string RemovePunctuation(string word)
{
    string result;
    locale loc;
    for (char c : word)
    {
        if (isalnum(c, loc))
           result += tolower(c, loc);
    }
    return result;
}
