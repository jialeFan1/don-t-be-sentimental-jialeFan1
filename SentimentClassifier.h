#ifndef SENYIMENTCLASSIFIER_H
#define SENYIMENTCLASSIFIER_H
#include <iostream>

#include "Read.h"
using namespace std;

class SentimentClassifier
{
private:

public:
  void train(Read &read, char* &argv)
  {
    read.ReadInForTrain(argv);
  };
  void predict(Read &read,char* &argv)
  {
    read.ReadInForPredict(argv);
  };
  void evaluatePredictions(Read &read,char* &argv3,char* &argv4,char* &argv5){
    read.evaluate(argv3);
    read.OutPut(argv4,argv5);
  };
};

#endif