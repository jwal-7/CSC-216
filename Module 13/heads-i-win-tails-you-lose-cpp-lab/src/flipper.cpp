#include "flipper.hpp"
#include <iostream>
#include <fstream>
#include <vector>


void flip(int numFlips = 10, int numTrials = 10, double probability = 50.00, std::string filename = "data.csv")
{
    srand(time(nullptr));
    std::vector<int> headValues;
    int numLandedHeads = 0;
    
    for (int i = 0; i < numTrials; i++) { 
        numLandedHeads = 0;
        for (int j = 0; j < numFlips; j++) {
            int randomNum = rand() % 100;
            if (randomNum < probability) {
                numLandedHeads++;
            }
        }
        headValues.push_back(numLandedHeads);
    }
    writeToFile(numFlips, numTrials, probability, headValues, filename);
}

void writeToFile(int numFlips, int numTrials, double probability, std::vector<int>& heads, std::string filename) 
{
    std::ofstream outFile;
    outFile.open(filename);

    while (!outFile) {
        outFile.close();
        outFile.clear();
    }

    outFile << "Number of flips (n),Trial Number (m),Probability of Heads (p),Number of Heads\n";

    for (int i = 0; i < heads.size() - 1; i++ ) 
    {
        outFile << numFlips << "," << i + 1 << "," << probability * 0.01 << "," << heads[i] << "\n";
    }
    outFile << numFlips << "," << numTrials << "," << probability * 0.01 << "," << heads[heads.size() - 1] << "\n";

    double average = sum(heads) / numTrials;

    outFile << "Average Value: " << average << "\n";
    outFile << "Expected Value (np): " << numFlips * (probability * 0.01) << "\n";


}

double sum(std::vector<int>& heads) 
{
    double s = 0.0;
    for (int n : heads) {
        s += n;
    }
    return s;
}


