#ifndef TOKEN_H
#define TOKEN_H
#include <iostream>
#include <vector>
#include <string>
#include "DSString.h"
#include "Read.h"

using namespace std;

class token
{
private:
    DSString word;
    int Frequency = 0;
    

public:
    token()
    {
        this->Frequency = 0;
    };

    token(DSString &word, int &sentiment)
    {
       
        this->word =word;
        update(sentiment);
        
        
    };

    void update(int &sentiment){
         if (sentiment == 0)
        {

            this->Frequency--;
        }
        else
        {
            this->Frequency++;
        }
    }

    int getFrequency()
    {
        return Frequency;
    };
    DSString getData()
    {
        return word;
    };
};
#endif