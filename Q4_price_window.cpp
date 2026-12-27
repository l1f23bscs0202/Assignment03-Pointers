/*
 * Name       : Akmal Sattar
 * Reg No     : L1F293BSCS0202
 * Assignment : 03 - Pointers
 * Question   : Q4 - Price Window
 */

#include <iostream>
#include <fstream>
using namespace std;

// moving pointer, no [ ]
int windowSum(const int* start, int len);

// first..last inclusive, no [ ]
const int* highest(const int* first, const int* last);

int main() {
    ifstream inFile("prices.txt");
    if (!inFile.is_open()) {
        cout << "prices.txt not found!" << endl;
        return 0;
    }

    int w;
    if (!(inFile >> w) || w <= 0) {
        cout << "Invalid window size!" << endl;
        return 0;
    }

    int prices[60];
    int n = 0;
    while (n < 60 && (inFile >> prices[n])) {
        n++;
    }
    inFile.close();

    if (n < w) {
        cout << "Not enough prices!" << endl;
        return 0;
    }

    ofstream outFile("windows.txt");
    if (!outFile.is_open()) {
        return 0;
    }

    int bestTotal = 0;
    int bestStartIdx = 0;
    int numWindows = n - w + 1;

    for (int k = 0; k < numWindows; k++) {
        int sum = windowSum(prices + k, w);
        outFile << "Days " << (k + 1) << "-" << (k + w) << ": " << sum << endl;
        if (k == 0 || sum > bestTotal) {
            bestTotal = sum;
            bestStartIdx = k;
        }
    }
    outFile.close();

    const int* maxPtr = highest(prices, prices + n - 1);
    int maxDay = static_cast<int>(maxPtr - prices) + 1;
    double avg = static_cast<double>(bestTotal) / w;

    cout << "Days read: " << n << endl;
    cout << "Window size: " << w << endl;
    cout << "Best window: days " << (bestStartIdx + 1) << "-" << (bestStartIdx + w)
        << ", total " << bestTotal << endl;
    cout << "Average in best window: " << avg << endl;
    cout << "Highest price: " << *maxPtr << " on day " << maxDay << endl;

    return 0;
}

int windowSum(const int* start, int len) {
    int sum = 0;
    const int* p = start;
    for (int i = 0; i < len; i++) {
        sum += *p;
        p++;
    }
    return sum;
}

const int* highest(const int* first, const int* last) {
    const int* best = first;
    for (const int* p = first + 1; p <= last; p++) {
        if (*p > *best) {
            best = p;
        }
    }
    return best;
}
