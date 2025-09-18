#include <iostream>
#include <fstream>
#include <string>

using namespace std;

string* LoadWords(string inputfilename, int &value){
    value = 0;
    int size = 100;
    string *array = new string[size];

    ifstream my_input;
    string word;
    my_input.open(inputfilename);
    while (my_input >> word){
        if (value == size){
            size *= 2;
            string *newarray = new string[size];
            for (int i = 0; i < value; i++){
                newarray[i] = array[i];
            }
            delete[] array;
            array = newarray;
        }
        array[value++] = word;
    }
    my_input.close();
    return array;
}

class NLP {
private:
    string filename;
    string* tokens;
    int* wordCounts;
    string* ngrams;
    int tokenCount;
    int ngramCount;
    int n;
    int sentimentScore;
    
    // Helper function to load file content into a string
    string loadFileContent(const string& filename) {
        ifstream file(filename);
        if (!file) {
            cerr << "Error opening file: " << filename << endl;
            return "";
        }
        string content, word;
        while (file >> word) {
            content += word + " ";
        }
        file.close();
        return content;
    }
    
    // Helper function to check if a character is a punctuation
    bool isPunctuation(char c) {
        return ispunct(c);
    }

    // Helper function to remove punctuation from a word
    string removePunctuation(const string& word) {
        string cleanWord;
        for (char c : word) {
            if (!isPunctuation(c)) {
                cleanWord += c;
            }
        }
        return cleanWord;
    }
    
public:
    void displayTokens() const {
        cout << "\nTokens: " << endl;
        for (int i = 0; i < tokenCount; ++i) {
            cout << tokens[i] << " (" << wordCounts[i] << "), ";
        }
        cout << endl;
    }

    void displayNGrams() const {
        cout << "\nN-grams (n=" << n << "): [";
        for (int i = 0; i < ngramCount; ++i) {
            cout << ngrams[i] << "], [";
        }
        cout << "]\n";
    }

    void displaySentimentScore() const {
        cout << "\nSentiment Score: " << sentimentScore << endl;
    }

    NLP(string inputfilename) : filename(inputfilename), tokens(nullptr), wordCounts(nullptr), 
                            ngrams(nullptr), tokenCount(0), ngramCount(0), n(0), sentimentScore(0) {
    this->calculateTokens();
    this->calculateSentiment();
}


    void calculateSentiment(){
        ifstream file(filename);

        int positiveWords = 0;
        string* positive = LoadWords("positive.txt", positiveWords);

        int negativeWords = 0;
        string* negative = LoadWords("negative.txt", negativeWords); 

        for(int i = 0; i < tokenCount; i++){
            for(int j = 0; j < positiveWords; j++){
                if (positive[j] == tokens[i]){
                    sentimentScore++;
                }
            }
            for(int j = 0; j < negativeWords; j++){
                if (negative[j] == tokens[i]){
                    sentimentScore--;
                }
            }
        }
    }

    int getSent(){return this->sentimentScore;}
    int getTokenCount(){return this->tokenCount;}
    string* getTokens(){return this->tokens;}

    void calculateTokens(){
        ifstream file(filename);
        int stopwordCount;
        string* stopwords = LoadWords("stopwords.txt", stopwordCount);

        tokenCount = 0;
        int size = 100;
        tokens = new string[size];
        wordCounts = new int[size]();

        string word;
        while (file >> word) {
            word = removePunctuation(word);
            bool isStopword = false;
            for (int i = 0; i < stopwordCount; ++i) {
                if (stopwords[i] == word) {
                    isStopword = true;
                    break;
                }
            }
            
            if (!isStopword) {
                bool found = false;
                for (int i = 0; i < tokenCount; ++i) {
                    if (tokens[i] == word) {
                        ++wordCounts[i];
                        found = true;
                        break;
                    }
                }
            
            if (!found) {
                if (tokenCount == size) {
                    size *= 2;
                    string* newTokens = new string[size];
                    int* newWordCounts = new int[size]();
                    for (int i = 0; i < tokenCount; ++i) {
                        newTokens[i] = tokens[i];
                        newWordCounts[i] = wordCounts[i];
                    }
                    delete[] tokens;
                    delete[] wordCounts;
                    tokens = newTokens;
                    wordCounts = newWordCounts;
                }
                tokens[tokenCount] = word;
                wordCounts[tokenCount] = 1;
                ++tokenCount;
            }
        }
    }
    delete[] stopwords;
    file.close();
    }

    void calculateNGrams(int num){
    if (ngrams) delete[] ngrams;  // Ensure previously allocated memory is freed
    this->n = num;
    ifstream file(filename);
    int size = 100;
    int num_words = 0;
    ngrams = new string[size];

    string word;
    while (file >> word) {
        word = removePunctuation(word);          
        if (num_words == size) {
            size *= 2;
            string* newngrams = new string[size];
            for (int i = 0; i < num_words; ++i) {
                newngrams[i] = ngrams[i];
            }
            delete[] ngrams;
            ngrams = newngrams;
        }
        ngrams[num_words++] = word;
    }

    file.close();
    string* ngramWords = new string[num_words - n + 1];  // Correct size for n-grams
    for (int i = 0; i <= num_words - n; i++) {
        string b;
        for (int j = 0; j < n; j++) {
            b += ngrams[i + j] + " ";

        }
        b = b.substr(0, b.length()-1);
        ngramWords[i] = b;
        ngramCount++;
    }

    ngrams = ngramWords;  // Caller must handle memory deallocation
}


    double calculateSimilarity(NLP a){
        double intersectionCount = 0;
        string* tokens1 = getTokens();
        string* tokens2 = a.getTokens();
        int totaltokencount = getTokenCount() + a.getTokenCount() + 1;
        for (int i = 0; i < tokenCount; i++){
            for (int j = 0; j < a.getTokenCount(); j++){
                if(tokens1[i] == tokens2[j]){
                    totaltokencount--;
                    intersectionCount++;
                }
            }
        }
        return intersectionCount / totaltokencount;
    }
};

int main() {
    NLP essay1("essay1.txt");
    NLP essay2("essay2.txt");
    NLP essay3("essay3.txt");
    NLP essay4("essay4.txt");

    cout << "Essay 1:" << endl;
    essay1.displayTokens();
    essay1.calculateNGrams(2);
    essay1.displayNGrams();
    essay1.displaySentimentScore();

    cout << "\nEssay 2:" << endl;
    essay2.displayTokens();
    essay2.calculateNGrams(3);
    essay2.displayNGrams();
    essay2.displaySentimentScore();

    cout << "\nEssay 3:" << endl;
    essay3.displayTokens();
    essay3.calculateNGrams(4);
    essay3.displayNGrams();
    essay3.displaySentimentScore();

    cout << "\nEssay 4:" << endl;
    essay4.displayTokens();
    essay4.calculateNGrams(1);
    essay4.displayNGrams();
    essay4.displaySentimentScore();

    cout << "\nSimilarity between Essay 1 and Essay 2: " << essay1.calculateSimilarity(essay2) << endl;
    cout << "Similarity between Essay 3 and Essay 4: " << essay3.calculateSimilarity(essay4) << endl;

    return 0;
}
