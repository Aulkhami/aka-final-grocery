#include "data.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <ios>
#include <iostream>
#include <random>
#include <ratio>
#include <string>
#include <thread>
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

// consts
const int SAMPLE_COUNT = 20;
const int PAGE_SIZE = 20;

// utils
void setArr(vector<Product> &arr, vector<Product> &unsorted, int n) {
    arr.clear();
    arr.assign(unsorted.begin(), unsorted.begin() + n);
};

void printProducts(vector<Product> &arr, int page) {
    if (page < 1) {
        cout << "Page out of bounds\n";
        return;
    }
    int start = (page - 1) * PAGE_SIZE;
    int end = start + PAGE_SIZE;
    if (end > arr.size()) {
        end = arr.size();
    }
    if (start >= end) {
        cout << "Page out of bounds\n";
        return;
    }

    int no_w = end <= 100 ? 4 : 8; // I could make this dynamic but naaahhhhhh
    int name_w = 20;
    int cat_w = 24;
    int stock_w = 5;

    cout << "============================================================\n";
    cout << left << setw(no_w) << "No." << setw(name_w) << "Name" << setw(cat_w)
         << "Category" << setw(stock_w) << "Stock" << "\n";
    cout << "------------------------------------------------------------\n";
    for (int i = start; i < start + PAGE_SIZE; ++i) {
        cout << left << setw(no_w) << i + 1 << setw(name_w)
             << arr[i].product_name << setw(cat_w) << arr[i].category << right
             << setw(stock_w) << arr[i].stock_quantity << "\n";
    }
    cout << "============================================================\n";
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        cout << "Usage: " << argv[0]
             << " <asc/dsc> <input size(n)> <sample size (optional)>\n";
        return 1;
    }

    vector<Product> data =
        readCSV("src/Grocery_Inventory_and_Sales_Dataset_50k.csv");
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

    // istg there's a way so that there's no duplicates in this part in order
    // to test the different cases, but my brain too tired and fried... anyways
    // TESTING THE ALGORITHMS!!!

    vector<double> i_ms(sampleCount);
    vector<double> m_ms(sampleCount);

    // AVERAGE CASE
    // insertionSort test (iterative algorithm)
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
    ofstream file("output/Average.csv");
    file << "n,time_ms_i,time_ms_m\n";
    for (int i = 0; i < sampleCount; ++i) {
        file << n_samples[i] << "," << i_ms[i] << "," << m_ms[i] << "\n";
    }
    file.close();
    // save the results
    vector<double> i_ms_avg(i_ms);
    vector<double> m_ms_avg(m_ms);

    // BEST CASE
    vector<Product> best(arr); // copy the already sorted array
    // insertionSort test (iterative algorithm)
    for (int i = 0; i < sampleCount; ++i) {
        setArr(arr, best, n_samples[i]);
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
    for (int i = 0; i < sampleCount; ++i) {
        setArr(arr, best, n_samples[i]);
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
    ofstream file_b("output/Best.csv");
    file_b << "n,time_ms_i,time_ms_m\n";
    for (int i = 0; i < sampleCount; ++i) {
        file_b << n_samples[i] << "," << i_ms[i] << "," << m_ms[i] << "\n";
    }
    file_b.close();
    // save the results
    vector<double> i_ms_best(i_ms);
    vector<double> m_ms_best(m_ms);

    // WORST CASE
    vector<Product> worst(arr);          // copy the already sorted array
    reverse(worst.begin(), worst.end()); // ...and then reverse it
    // insertionSort test (iterative algorithm)
    for (int i = 0; i < sampleCount; ++i) {
        setArr(arr, worst, n_samples[i]);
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
    for (int i = 0; i < sampleCount; ++i) {
        setArr(arr, worst, n_samples[i]);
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
    ofstream file_w("output/Worst.csv");
    file_w << "n,time_ms_i,time_ms_m\n";
    for (int i = 0; i < sampleCount; ++i) {
        file_w << n_samples[i] << "," << i_ms[i] << "," << m_ms[i] << "\n";
    }
    file_w.close();
    // save the results
    vector<double> i_ms_wrst(i_ms);
    vector<double> m_ms_wrst(m_ms);

    cout << "=========================================\n";
    cout << "INSERTION SORT (Iterative Algorithm)\n";
    cout << "=========================================\n";
    cout << right << setw(16) << "Input Size (n)" << setw(30) << "Runtime (ms)"
         << "\n";
    cout << "----------------------------------------------------------\n";
    cout << right << setw(16) << "" << setw(12) << "Average" << setw(12)
         << "Best" << setw(12) << "Worst"
         << "\n";
    cout << "==========================================================\n";
    for (int i = 0; i < sampleCount; ++i) {
        cout << right << setw(16) << n_samples[i] << setw(12) << i_ms_avg[i]
             << setw(12) << i_ms_best[i] << setw(12) << i_ms_wrst[i] << "\n";
    }

    cout << "==========================================================\n";
    cout << "MERGE SORT (Recursive Algorithm)\n";
    cout << "==========================================================\n";
    cout << right << setw(16) << "Input Size (n)" << setw(30) << "Runtime (ms)"
         << "\n";
    cout << "----------------------------------------------------------\n";
    cout << right << setw(16) << "" << setw(12) << "Average" << setw(12)
         << "Best" << setw(12) << "Worst"
         << "\n";
    cout << "==========================================================\n";
    for (int i = 0; i < sampleCount; ++i) {
        cout << right << setw(16) << n_samples[i] << setw(12) << m_ms_avg[i]
             << setw(12) << m_ms_best[i] << setw(12) << m_ms_wrst[i] << "\n";
    }

    // automatically run the thang on a diff thread
    thread threads[] = {
        thread(system, "./.venv/bin/python src/graph.py Average"),
        thread(system, "./.venv/bin/python src/graph.py Best"),
        thread(system, "./.venv/bin/python src/graph.py Worst"),
    };

    // display the actual prawdawcths
    char display = 'y';
    cout << "Display data? (y/n) ";
    cin >> display;
    if (display != 'y') {
        for (int i = 0; i < 3; ++i) {
            if (threads[i].joinable()) {
                threads[i].join();
            }
        }
        return 0;
    }
    cin.clear();

    int choice = 1;
    bool sorted = false;
    while (choice >= 0) {
        if (choice == 0) {
            choice = 1;
            sorted = !sorted;
        }

        cout
            << "============================================================\n";
        if (sorted) {
            cout << "SORTED PRODUCTS BY STOCK "
                 << (ascending ? "(ascending)" : "(descending)") << " | Page "
                 << choice << "\n";
            printProducts(arr, choice);
        } else {
            cout << "UNSORTED PRODUCTS" << " | Page " << choice << "\n";
            ;
            printProducts(unsorted, choice);
        }

        cout << "Select page (1-" << ceil((float)n / PAGE_SIZE)
             << ") (0 to switch between sorted and unsorted) (-1 to exit): ";
        cin >> choice;
        cin.clear();
    }

    for (int i = 0; i < 3; ++i) {
        if (threads[i].joinable()) {
            threads[i].join();
        }
    }

    return 0;
}
