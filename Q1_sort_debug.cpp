/*
 * Name       : Akmal Sattar
 * Reg No     : L1F23BSCS0202
 * Assignment : 03 - Pointers
 * Question   : Q1 - Score Sorter (Debugging)
 */

#include <iostream>
using namespace std;

void swapPtr(int* a, int* b);
void sortThree(int* a, int* b, int* c);
int  sumThree(const int* a, const int* b, const int* c);

int main() {
    int x, y, z;
    cout << "Enter three scores: ";
    cin >> x >> y >> z;

    // FIX 1: sortThree expects the addresses of x, y, and z, not their values
    sortThree(&x, &y, &z);
    cout << "Sorted: " << x << " " << y << " " << z << endl;

    // FIX 2: point top to z before dereferencing it so it does not write to garbage memory
    int* top = &z;
    *top = z;
    cout << "Highest: " << *top << endl;

    cout << "Total: " << sumThree(&x, &y, &z) << endl;
    return 0;
}

void swapPtr(int* a, int* b) {
    // FIX 3: dereference a and b to swap the actual integers instead of local pointer copies
    int t = *a;
    *a = *b;
    *b = t;
}

void sortThree(int* a, int* b, int* c) {
    // FIX 4: compare the pointed-to values (*a and *b), not their pointer addresses
    if (*a > *b) swapPtr(a, b);
    if (*b > *c) swapPtr(b, c);
    // FIX 5: pass int* pointers directly to swapPtr, not their addresses (&a, &b)
    if (*a > *b) swapPtr(a, b);
}

int sumThree(const int* a, const int* b, const int* c) {
    // FIX 6: do not modify *a through a const int* pointer; return the sum directly
    return *a + *b + *c;
}

