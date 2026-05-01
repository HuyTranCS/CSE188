#include "chatbot.h"

int main() {
    Chatbot bot;
    
    // Create a list of all your embedding files
    vector<string> databases = {
        "healthcare_embeddings.txt",
        "tech_embeddings.txt",
        "finance_embeddings.txt",
        "biology_embeddings.txt",
        "chemistry_embeddings.txt"
    };

    // Load
    bot.loadFAQs(databases);

    string userInput;
    cout << "*--------------Course 188 Project-----------------*\n";
    cout << "Name: Huy Tran\n";
    cout << "Student ID: 2040431\n";
    cout << "--------------------------------------------------\n";
    cout << "This chatbot uses pre-computed embeddings from Python to answer questions based on cosine similarity.\n";
    cout << "You can ask questions related to healthcare, technology, finance, and biology.\n";
    cout << "Type 'exit' to quit the chatbot.\n";
    cout << "--------------------------------------------------\n";
    cout << "Topaz Chatbot Started\n";
    cout << "\nHello! I am your smart FAQ chatbot, designed to help answer questions in four main areas:\n";
    cout << "- Healthcare\n";
    cout << "- Technology\n";
    cout << "- Finance\n";
    cout << "- Biology\n";
    cout << "- Chemistry\n";
    cout << "- Education\n";
    cout << "Whether you want to learn about medical terms, computer concepts, financial basics,\n" 
         << "or biological processes, I am here to provide quick and simple answers.\n";
    cout << "My goal is to make information easy to understand and accessible for everyone.\n";
    cout << "Just ask your question, and I will do my best to help you!\n";
    while (true) {
        cout << "\nType in your question: ";
        getline(cin, userInput);

        if (userInput == "exit")
            break;

        cout << "Topaz: " << bot.getBestAnswer(userInput) << endl;
    }

    return 0;
}