#ifndef Read_H
#define Read_H

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <algorithm>
#include "DSString.h"
#include "token.h"
#include "porter2_stemmer.h"

using namespace std;

class Read
{

private:
    DSString word;
    DSString word4Test;
    vector<token> tokens;
    vector<int> id;
    vector<int> answer;
    vector<int> results;

public:
    void OutPut(char* &argv4,char* &argv5)
    {
        ofstream accuracy_file;
        ofstream results_file;
        accuracy_file.open(argv4);
        results_file.open(argv5);
        if (!accuracy_file.is_open() || !results_file.is_open())
        {
            cout << "File not open!\n";
            return;
        }// makesure files are opened 
        double cnt = 0;
        for (size_t i = 0; i < answer.size(); ++i)
        {
            if (results.at(i) != answer.at(i))
            {
                cnt++;
            }
        }// this cnt is the time my resut != answer 
        double accuracy = 1 - cnt / answer.size(); // gives me the accuracy
        accuracy_file << accuracy << "\n"; // write accuracy as the frist line

        for (size_t i = 0; i < answer.size(); ++i)
        {
            results_file << answer.at(i) << "," << id.at(i) << "\n";
            accuracy_file<< answer.at(i) << "," << results.at(i) << "," << id.at(i) << "\n";
        }

        accuracy_file.close();
        results_file.close();
    };

    void evaluate(char* &argv3)
    {
        ifstream file(argv3);
        if (!file.is_open())
        {
            cout << "File not open!\n";
            return;
        }

        string line;
        bool firstLine = true;
        while (getline(file, line))
        {
            if (firstLine)
            {
                firstLine = false;
                continue;
            }
            stringstream ss(line);
            string result, id;
            getline(ss, result, ',');
            results.push_back(stoi(result));
            getline(ss, id, ',');
        }
        file.close();
    };

    void ReadInForPredict(char* &argv)
    {
        ifstream file(argv);
        if (!file.is_open())
        {
            cout << "File not open!\n";
            return;
        }// make sure file is opend 
        string line;
        bool firstLine = true;
        while (getline(file, line))
        {
            if (firstLine)
            {
                firstLine = false;
                continue;
            }// skips the first line
            word = line.c_str(); //use operator =  line.c_str() (returns a char*)
            int PosOrNeg = 0; // this is the sum of the frequncy of word in each tweet
            int idnum;
            idnum = stoi(line.substr(0, word.DSfind(',') - 1)); // idnum = word to int at before fisrt ","
            id.push_back(idnum);
            word = word.substring(word.DSrfind(',')+ 1, word.length()-word.DSrfind(',')).c_str();// word is a DSString obj and now = the text after the last ',' which is the tweet
            string tweet = word.c_str();
            istringstream iss(tweet);
            string SingleWord;
            while (iss >> SingleWord)
            {
                if (SingleWord.at(0) == '@')
                {
                    continue;
                }
                stem(SingleWord);
                word4Test = DSString(SingleWord).toLower();
                if (word4Test.length() <= 2 || word[0] == word[1]|| word[word.length()] == word[word.length()-1])
                {// avoid words like ooo, zerttttt
                    continue;
                }
                int index = binarySearch(tokens, word4Test); // use binary search
                if (index == -1)
                {
                    continue;
                }
                else
                {
                    PosOrNeg += tokens.at(index).getFrequency(); // update the PosOrNeg using getfrequncy every time find this word in token
                }
            }
            answer.push_back(POSNEG(PosOrNeg));
        }
        file.close();
    };

    void ReadInForTrain(char* &argv)
    {
        ifstream file(argv);
        if (!file.is_open())
        {
            cout << "File not open!\n";
            return;
        }// make sure file is opend.
        string line;
        bool firstLine = true;

        while (getline(file, line))
        {
            if (firstLine)
            {
                firstLine = false;
                continue;
            }// skips the first line
            word = line.c_str(); 
            int sentiment;
            sentiment = stoi(line.substr(0, word.DSfind(','))); // sentiment = first word to int. 
            word = DSString(word.substring(word.DSrfind(',')+ 1, word.length()-word.DSrfind(','))); // word is a DSString obj and now = the text after the last ',' which is the tweet
            string tweet = word.c_str();
            istringstream iss(tweet);
            string SingleWord;
            while (iss >> SingleWord)
            {
                if (SingleWord.at(0) == '@')
                {
                    continue;
                }
                stem(SingleWord);
                word = DSString(SingleWord).toLower();
                if (word.length() <= 2 || word[0] == word[1] || word[word.length()] == word[word.length()-1])
                {// avoid words like ooo, zerttttt
                    continue;
                }
                int index = search(tokens, word);
                if (index != -1) // -1 means found
                {
                    tokens.at(index).update(sentiment); // update the frequncy of this token
                }
                else
                {
                    tokens.push_back(token(word, sentiment)); // push back if not found
                }
            }
        }
        mergeSort(tokens, 0, tokens.size() - 1); // sort the vector
        StopwordErase(); // StopwordErase
        file.close();
    };
    void stem(string &SingleWord)
    {
        string to_stem = SingleWord;
        Porter2Stemmer::trim(to_stem);
        Porter2Stemmer::stem(to_stem);
        SingleWord = to_stem;
    } // this function stems every single word;

    void StopwordErase()
    {
        ifstream file("../Stopwords/stop_words.csv");
        if (!file.is_open())
        {
            cout << "File not open!\n";
            return;
        }
        string line;
        while (getline(file, line))
        {
            word = line.c_str();
            int index = binarySearch(tokens, word);
            if (index == -1)
            {
                continue;
            }
            else
            {
                tokens.erase(tokens.begin() + index);
            }
        }
    }// This function Erase the stopwords from the token vector.

    int search(vector<token> &tokens, DSString &word)
    {
        int index = -1;
        for (size_t i = 0; i < tokens.size(); ++i)
        {
            if (tokens.at(i).getData() == word)
            {
                return i;
            }
        }
        return index;
    };

    int POSNEG(int &PosOrNeg)
    {
        if (PosOrNeg > -4)
        {
            return 4;
        }
        else
        {
            return 0;
        }
    }; // This POSNEG returns the result of sentiment depends on the int &PosOrNeg which repersents the sum of frequncy of each word in a tweet.
    int binarySearch(vector<token> &tokens, DSString &word)
    {
        int left = 0;
        int right = tokens.size() - 1;
        while (left <= right)
        {
            int mid = (left + right) / 2;
            if (tokens[mid].getData() == word)
            {
                return mid;
            }
            else if (tokens[mid].getData() < word)
            {
                left = mid + 1;
            }
            else
            {
                right = mid - 1;
            }
        }
        return -1; // word not found
    };

    void mergeSort(vector<token> &tokens, int left, int right)
    {
        if (left < right)
        {
            int mid = left + (right - left) / 2;
            mergeSort(tokens, left, mid);
            mergeSort(tokens, mid + 1, right);
            merge(tokens, left, mid, right);
        }
    };

    void merge(vector<token> &tokens, int left, int mid, int right)
    {
        int i, j, k;
        int n1 = mid - left + 1;
        int n2 = right - mid;
        vector<token> L(n1), R(n2);

        for (i = 0; i < n1; i++)
            L[i] = tokens[left + i];
        for (j = 0; j < n2; j++)
            R[j] = tokens[mid + 1 + j];

        i = 0;
        j = 0;
        k = left;
        while (i < n1 && j < n2)
        {
            if (L[i].getData() < R[j].getData())
            {
                tokens[k] = L[i];
                i++;
            }
            else
            {
                tokens[k] = R[j];
                j++;
            }
            k++;
        }

        while (i < n1)
        {
            tokens[k] = L[i];
            i++;
            k++;
        }

        while (j < n2)
        {
            tokens[k] = R[j];
            j++;
            k++;
        }
    };
};

#endif