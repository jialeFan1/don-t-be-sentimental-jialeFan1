#include "DSString.h"

DSString::DSString()
{
    len = 0;
    data = nullptr;
};

DSString::DSString(const char *cmm)
{
    len = 0;
    while (cmm[len] != '\0')
    {
        len++;
    }
    data = new char[len];
    for (size_t i = 0; i < len; i++)
    {
        data[i] = cmm[i];
    }
};

DSString::DSString(std::string &tweet)
{
    len = tweet.length();
    data = new char[len + 1];
    size_t i, j;
    for (i = 0, j = 0; i < len; i++)
    {
        if ((tweet[i] >= 'a' && tweet[i] <= 'z')||(tweet[i] >= 'A' && tweet[i] <= 'Z'))
        {
            data[j++] = tweet[i];
        }else if(tweet[i]=='@'){
            j++;
        }else{
            data[j++] = ' ';
        }
    }
    data[j] = '\0';
    len = j;
};

DSString::DSString(const DSString &other)
{
    len = other.len;
    data = new char[len];
    for (size_t i = 0; i < len; i++)
    {
        data[i] = other.data[i];
    }
};

DSString::~DSString()
{
    delete[] data;
};

DSString &DSString::operator=(const DSString &other)
{
    if (this != &other)
    {
        delete[] data;
        len = other.len;
        data = new char[len];
        for (size_t i = 0; i < len; i++)
        {
            data[i] = other.data[i];
        }
    }
    return *this;
};

size_t DSString::length() const
{
    return len;
};

char &DSString::operator[](size_t index)
{
    return data[index];
};

DSString DSString::operator+(const DSString &Other) const
{
    size_t new_len = len + Other.len;
    char *new_data = new char[new_len + 1];
    for (size_t i = 0; i < len; i++)
    {
        new_data[i] = data[i];
    }
    for (size_t i = 0; i < Other.len; i++)
    {
        new_data[len + i] = Other.data[i];
    }
    new_data[new_len] = '\0';
    DSString newString(new_data);
    delete[] new_data;
    return newString;
};

bool DSString::operator==(const DSString &Other) const
{
    if (len != Other.len)
    {
        return false;
    }
    for (size_t i = 0; i < len; i++)
    {
        if (data[i] != Other.data[i])
        {
            return false;
        }
    }
    return true;
};

bool DSString::operator<(const DSString &Other) const
{
    size_t min_len = std::min(len, Other.len);
    for (size_t i = 0; i < min_len; i++)
    {
        if (data[i] < Other.data[i])
        {
            return true;
        }
        else if (data[i] > Other.data[i])
        {
            return false;
        }
    }
};

bool DSString::operator>(const DSString &Other) const
{
    size_t min_len = std::min(len, Other.len);
    for (size_t i = 0; i < min_len; i++)
    {
        if (data[i] > Other.data[i])
        {
            return true;
        }
        else if (data[i] < Other.data[i])
        {
            return false;
        }
    }
};

DSString DSString::substring(size_t start, size_t numChars) const
{
    if (start >= len)
    {
        return DSString();
    }
    size_t copyCount = std::min(numChars, len - start);
    char *substrData = new char[copyCount + 1];
    size_t i;
    for (i = 0; i < copyCount; i++)
    {
        substrData[i] = data[start + i];
    }
    substrData[i] = '\0';
    return DSString(substrData);
};

DSString DSString::toLower() const
{
    for (size_t i = 0; i < this->len; i++)
    {
        if (this->data[i] >= 'A' && this->data[i] <= 'Z')
        {
            this->data[i] = this->data[i] + ('a' - 'A');
        }
    }
    return this->data;
};

size_t DSString::DSrfind(char c) const {
    for (size_t i = this->len - 1; i >= 0; i--) {
        if (this->data[i] == c) {
            return i;
        }
    }
    return -1;
}

size_t DSString::DSfind(char c) const {
    for (size_t i = 0; i < this->len; i++) {
        if (this->data[i] == c) {
            return i;
        }
    }
    return -1;
}

char *DSString::c_str() const
{
    return data;
};

std::ostream &operator<<(std::ostream &out, const DSString &word)
{
    //delete[] word.data;
    out << word.data;
    return out;
};

std::istream &operator>>(std::istream &in, DSString &word)
{
    //delete[] word.data;
    in >> word.data;
    return in;
};