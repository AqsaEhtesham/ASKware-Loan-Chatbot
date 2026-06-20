#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
#include <cctype>
using namespace std;

// Safe function to trim whitespace from string
string trim(const string& str)
{
    if (str.empty())
        return str;

    int first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos)
        return ""; // All whitespace

    int last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

// Function to convert string to lowercase
string toLowerCase(const string& str)
{
    string result = str;
    transform(result.begin(), result.end(), result.begin(), [](unsigned char c) { return tolower(c); });
    return result;
}

// Function to clean and normalize a word (remove punctuation, convert to lowercase)
string cleanWord(const string& word)
{
    string cleaned;
    for (unsigned char c : word)
    {
        if (isalnum(c))
        {
            cleaned += tolower(c);
        }
    }
    return cleaned;
}

// Function to tokenize a string into words with normalization
set<string> tokenize(const string& str)
{
    set<string> tokens;
    stringstream ss(str);
    string word;

    while (ss >> word)
    {
        string cleaned = cleanWord(word);
        if (!cleaned.empty())
        {
            tokens.insert(cleaned);
        }
    }

    return tokens;
}

// Function to calculate IoU (Intersection over Union) between two sets of tokens
double calculateIoU(const set<string>& set1, const set<string>& set2)
{
    if (set1.empty() && set2.empty())
        return 0.0;

    set<string> intersection;
    set<string> unionSet;

    // Find intersection
    for (const auto& token : set1)
    {
        if (set2.find(token) != set2.end())
        {
            intersection.insert(token);
        }
        unionSet.insert(token);
    }

    // Add all tokens from set2 to union
    for (const auto& token : set2)
    {
        unionSet.insert(token);
    }

    if (unionSet.empty())
    {
        return 0.0;
    }

    // Calculate IoU with proper casting
    return static_cast<double>(intersection.size()) / static_cast<double>(unionSet.size());
}

// Function to load the conversation pairs from the file
bool loadCorpus(const string& filename, vector<pair<string, string>>& corpus)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cerr << "Error: Could not open file " << filename << endl;
        return false;
    }

    string line;
    string human1, human2;

    while (getline(file, line))
    {
        // Safely trim whitespace
        line = trim(line);

        if (line.empty())
            continue;

        if (line.find("Human 1:") == 0)
        {
            if (line.length() > 8)
            {
                human1 = trim(line.substr(8));
            }
            else
            {
                human1 = "";
            }
        }
        else if (line.find("Human 2:") == 0)
        {
            if (line.length() > 8)
            {
                human2 = trim(line.substr(8));
            }
            else
            {
                human2 = "";
            }

            // Only add if both are non-empty
            if (!human1.empty() && !human2.empty())
            {
                corpus.push_back({ human1, human2 });
            }

            // Reset for next pair
            human1.clear();
            human2.clear();
        }
    }

    file.close();

    return !corpus.empty();
}

// Function to select the best response based on IoU
string getResponse(const string& userInput, const vector<pair<string, string>>& corpus)
{
    set<string> userTokens = tokenize(userInput);

    if (userTokens.empty())
    {
        return "I didn't catch that. Could you say something?";
    }

    double maxIoU = 0.0;
    string bestResponse;

    for (const auto& pair : corpus)
    {
        set<string> human1Tokens = tokenize(pair.first);
        double iou = calculateIoU(userTokens, human1Tokens);

        if (iou > maxIoU)
        {
            maxIoU = iou;
            bestResponse = pair.second;
        }
    }

    // If no good match found (IoU too low), return an uncertainty response
    if (maxIoU < 0.1 || bestResponse.empty())
    {
        return "I'm not sure how to respond to that. Can you rephrase or ask something else?";
    }

    return bestResponse;
}