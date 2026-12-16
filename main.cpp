#include "data.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <ios>
#include <iostream>
#include <random>
#include <ratio>
#include <string>
#include <vector>
using namespace std;

// INSERTION

void insertionSortAsc(vector<Product> &arr) {
    int n = arr.size();
    for (int i = 1; i < n; ++i) {
        Product cur = arr[i];
        int j = i - 1;
        while (j >= 0 && cur.stock_quantity < arr[j].stock_quantity) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = cur;
    }
};

void insertionSortDsc(vector<Product> &arr) {
    int n = arr.size();
    for (int i = 1; i < n; ++i) {
        Product cur = arr[i];
        int j = i - 1;
        while (j >= 0 && cur.stock_quantity > arr[j].stock_quantity) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = cur;
    }
};

// MERGE

void mergeSortAsc(vector<Product> &arr, int left, int right) {
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;
    mergeSortAsc(arr, left, mid);
    mergeSortAsc(arr, mid + 1, right);

    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Product> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0;
    int k = left;

    while (i < n1 && j < n2) {
        if (L[i].stock_quantity <= R[j].stock_quantity) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSortDsc(vector<Product> &arr, int left, int right) {
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;
    mergeSortDsc(arr, left, mid);
    mergeSortDsc(arr, mid + 1, right);

    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Product> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0;
    int k = left;

    while (i < n1 && j < n2) {
        if (L[i].stock_quantity >= R[j].stock_quantity) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// utils
void setArr(vector<Product> &arr, vector<Product> &unsorted, int n) {
    arr.clear();
    arr.assign(unsorted.begin(), unsorted.begin() + n);
};

// consts
const int SAMPLE_COUNT = 20;

int main(int argc, char *argv[]) {
    if (argc < 3) {
        cout << "Usage: " << argv[0]
             << " <asc/dsc> <input size(n)> <sample size (optional)>\n";
        return 1;
    }

    vector<Product> data =
        readCSV("Grocery_Inventory_and_Sales_Dataset_50k.csv");
    random_device rd;
    mt19937 gen(rd());

    shuffle(data.begin(), data.end(), gen);

    // decide whether to sort ascending or descending
    // ascending = false means it's descending
    // I could use an enum but this is easier, man
    bool ascending = true;
    if (strcmp(argv[1], "asc") == 0) {
        ascending = true;
    } else if (strcmp(argv[1], "dsc") == 0) {
        ascending = false;
    } else {
        cout << "Invalid sorting direction\n";
    }

    // sample size, how many instances of n we're gonna test up to n
    int sampleCount = SAMPLE_COUNT;
    if (argc >= 4) {
        sampleCount = stoi(argv[3]);
        if (sampleCount < 1) {
            cout << "Sample count must at least be 1\n";
            return 1;
        }
    }

    // max input size to test (n)
    int n = stoi(argv[2]);
    if (n > data.size()) {
        cout << "Input size (n) out of range (max 50_000)\n";
        return 1;
    } else if (n < sampleCount) {
        cout << "Input size (n) must at least be equal to sample size: "
             << sampleCount << "\n";
        return 1;
    }

    // concatenate the dang vector to n
    vector<Product> unsorted;
    vector<Product> arr;
    unsorted.assign(data.begin(), data.begin() + n);

    // get the n samples up to n
    vector<int> n_samples;
    for (int i = 1; i <= sampleCount; ++i) {
        n_samples.push_back(n * i / sampleCount);
    }
    n_samples[sampleCount - 1] = n;

    // insertionSort test (iterative algorithm)
    vector<double> i_ms(sampleCount);
    for (int i = 0; i < sampleCount; ++i) {
        setArr(arr, unsorted, n_samples[i]);
        chrono::time_point start = chrono::high_resolution_clock::now();
        if (ascending) {
            insertionSortAsc(arr);
        } else {
            insertionSortDsc(arr);
        }
        chrono::time_point end = chrono::high_resolution_clock::now();

        i_ms[i] = chrono::duration<double, milli>(end - start).count();
    }

    // mergeSort test (recursive algorithm)
    vector<double> m_ms(sampleCount);
    for (int i = 0; i < sampleCount; ++i) {
        setArr(arr, unsorted, n_samples[i]);
        chrono::time_point start = chrono::high_resolution_clock::now();
        if (ascending) {
            mergeSortAsc(arr, 0, n_samples[i] - 1);
        } else {
            mergeSortDsc(arr, 0, n_samples[i] - 1);
        }
        chrono::time_point end = chrono::high_resolution_clock::now();

        m_ms[i] = chrono::duration<double, milli>(end - start).count();
    }

    // put em in a file
    ofstream file("output/test.csv");
    file << "n,time_ms_i,time_ms_m\n";
    for (int i = 0; i < sampleCount; ++i) {
        file << n_samples[i] << "," << i_ms[i] << "," << m_ms[i] << "\n";
    }
    file.close();

    cout << "=========================================\n";
    cout << "INSERTION SORT (Iterative Algorithm)\n";
    cout << "=========================================\n";
    cout << right << setw(18) << "Input Size (n)" << setw(20) << "Runtime (ms)"
         << "\n";
    cout << "=========================================\n";
    for (int i = 0; i < sampleCount; ++i) {
        cout << right << setw(18) << n_samples[i] << setw(18) << i_ms[i]
             << "\n";
    }

    cout << "=========================================\n";
    cout << "MERGE SORT (Recursive Algorithm)\n";
    cout << "=========================================\n";
    cout << right << setw(18) << "Input Size (n)" << setw(20) << "Runtime (ms)"
         << "\n";
    cout << "=========================================\n";
    for (int i = 0; i < sampleCount; ++i) {
        cout << right << setw(18) << n_samples[i] << setw(18) << m_ms[i]
             << "\n";
    }

    // automatically run the thang
    system("./.venv/bin/python graph.py");

    return 0;
}