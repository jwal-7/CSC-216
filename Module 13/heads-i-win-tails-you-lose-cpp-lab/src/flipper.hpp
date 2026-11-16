#include <vector>
#include <string>

void flip(int numFlips, int numTrials, double probability, std::string filename);
void writeToFile(int numFlips, int numTrials, double probability, std::vector<int>& heads, std::string filename);
double sum(std::vector<int>& heads);
