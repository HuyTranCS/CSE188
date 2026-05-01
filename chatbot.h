#ifndef CHATBOT_H
#define CHATBOT_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct FAQ {
    string question;
    string answer;
    vector<double> embedding; // Stores the dense PyTorch vector
};

class Chatbot {
private:
    vector<FAQ> faqs;
    double cosineSimilarity(const vector<double>& vecA, const vector<double>& vecB);

public:
    // Notice how clean this is now! We just load and search.
    void loadFAQs(const vector<string>& filenames);
    string getBestAnswer(string userInput);
};

#endif