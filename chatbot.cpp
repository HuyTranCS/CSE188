#include "chatbot.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <cstdlib> // For popen

// 1. Load the pre-computed Python embeddings
void Chatbot::loadFAQs(const vector<string>& filenames) {
    for (const string& filename : filenames) {
        ifstream file(filename);
        
        if (!file.is_open()) {
            cerr << "Warning: Could not open database file: " << filename << endl;
            continue; 
        }

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string question, answer, vectorStr;

            getline(ss, question, '|');
            getline(ss, answer, '|');
            getline(ss, vectorStr);

            vector<double> embedding;
            stringstream vecSS(vectorStr);
            string val;
            while (getline(vecSS, val, ',')) {
                try {
                    embedding.push_back(stod(val));
                } catch (...) {
                    continue;
                }
            }

            faqs.push_back({question, answer, embedding});
        }
        file.close();
    }
    
}

// 2. The core math for comparing vectors
double Chatbot::cosineSimilarity(const vector<double>& vecA, const vector<double>& vecB) {
    double dotProduct = 0.0, normA = 0.0, normB = 0.0;
    
    for (size_t i = 0; i < vecA.size(); i++) {
        dotProduct += vecA[i] * vecB[i];
        normA += vecA[i] * vecA[i];
        normB += vecB[i] * vecB[i];
    }
    
    if (normA == 0.0 || normB == 0.0) return 0.0;
    return dotProduct / (sqrt(normA) * sqrt(normB));
}

// 3. Call out to Python to embed the user's live question
vector<double> getQueryEmbedding(string userInput) {
    vector<double> embedding;
    
    // Windows specific: 'python' might need to be 'python3' or a full path depending on the environment
    string command = "python embedder.py \"" + userInput + "\" 2>nul";
    
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        cerr << "Error: Could not run Python script." << endl;
        return embedding;
    }

    char buffer[4096];
    string result = "";
    while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
        result += buffer;
    }
    pclose(pipe);

    // Convert the printed Python string back into a C++ double vector
    stringstream vecSS(result);
    string val;
    while (getline(vecSS, val, ',')) {
        try {
            embedding.push_back(stod(val));
        } catch (...) {
            continue;
        }
    }
    
    return embedding;
}

// 4. Find the best match
string Chatbot::getBestAnswer(string userInput) {
    vector<double> userVector = getQueryEmbedding(userInput);
    
    if (userVector.empty()) return "Sorry, I encountered an error talking to the embedding model.";

    double bestScore = -1.0;
    string bestAnswer = "Sorry, I don't understand your question.";

    for (const auto& faq : faqs) {
        // Safety check to ensure vectors are the exact same dimension before calculating
        if (userVector.size() != faq.embedding.size()) continue;

        double score = cosineSimilarity(userVector, faq.embedding);

        // 0.5 threshold ensures we don't return an answer for complete gibberish
        if (score > bestScore && score > 0.5) { 
            bestScore = score;
            bestAnswer = faq.answer;
        }
    }

    return bestAnswer;
}