#include <iostream>
#include <chrono>

#include "SentimentClassifier.h"
#include "DSString.h"
#include "Read.h"

int main(int argc, char** argv)
{
    for (int i = 0; i < argc; i++){
        cout << argv[i] << endl;
    } 
    
    // set_timer
    auto start = std::chrono::high_resolution_clock::now();

    Read read; 
    SentimentClassifier classifier;
    classifier.train(read,argv[1]);
    classifier.predict(read,argv[2]);
    classifier.evaluatePredictions(read,argv[3],argv[4],argv[5]);

    //stop_timer
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Elapsed time: " << elapsed.count() << " seconds\n";
    return 0;
    // ./sentiment data/train_dataset_20k.csv data/test_dataset_10k.csv data/test_dataset_sentiment_10k.csv results.csv accuracy.txt
}