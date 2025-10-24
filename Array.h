#ifndef ARRAY_H
#define ARRAY_H

#include "WordPair.h"


class Array
{
    public:
        Array();
    protected:
        void extendSize();

    private:
        int size;
        WordPair *data;
};

#endif // ARRAY_H
