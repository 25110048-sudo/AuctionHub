#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <random>

using namespace std;
using namespace std::chrono;

struct Bid {
    string bidderId;
    double amount;
    long long timestamp;
    int auctionId;
};

// So sanh 2 bid theo amount, neu bang nhau thi theo timestamp
bool lessBid(const Bid& a, const Bid& b) {
    if (a.amount != b.amount)
        return a.amount < b.amount;

    return a.timestamp < b.timestamp;
}

// In danh sach bid
void printBids(const vector<Bid>& v, size_t limit = 10) {
    for (size_t i = 0; i < min(v.size(), limit); i++) {
        cout << v[i].bidderId << " "
             << v[i].amount << " "
             << v[i].timestamp << endl;
    }

    if (v.size() > limit)
        cout << "... (" << v.size() << " total)" << endl;
}

// Doc du lieu tu file
bool loadBids(const string& path, vector<Bid>& out) {
    ifstream f(path);

    if (!f)
        return false;

    Bid b;

    while (f >> b.bidderId >> b.amount
             >> b.timestamp >> b.auctionId) {
        out.push_back(b);
    }

    return !out.empty();
}

// A. INSERTION SORT - Tang dan
void insertionSort(vector<Bid>& v) {
    for (int i = 1; i < (int)v.size(); i++) {
        Bid key = v[i];
        int j = i - 1;

        while (j >= 0 && lessBid(key, v[j])) {
            v[j + 1] = v[j];
            j--;
        }

        v[j + 1] = key;
    }
}

// B. SELECTION SORT - Giam dan
void selectionSort(vector<Bid>& v) {
    int n = v.size();

    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;

        for (int j = i + 1; j < n; j++) {
            if (lessBid(v[maxIndex], v[j])) {
                maxIndex = j;
            }
        }

        if (maxIndex != i) {
            swap(v[i], v[maxIndex]);
        }
    }
}

// C. INTERCHANGE SORT - Tang dan
void interchangeSort(vector<Bid>& v) {
    int n = v.size();
    int swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (lessBid(v[j], v[i])) {
                swap(v[i], v[j]);
                swaps++;
            }
        }
    }

    cout << "Total swaps: " << swaps << endl;
}

// D. BUBBLE SORT - Early Stop
bool bubbleSortEarlyStop(vector<Bid>& v) {
    int n = v.size();
    bool firstPassStable = true;

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            if (lessBid(v[j + 1], v[j])) {
                swap(v[j], v[j + 1]);
                swapped = true;
            }
        }

        if (i == 0 && swapped) {
            firstPassStable = false;
        }

        if (!swapped) {
            break;
        }
    }

    if (firstPassStable)
        cout << "STABLE" << endl;
    else
        cout << "UNSTABLE" << endl;

    return firstPassStable;
}

// E. QUICK SORT - Median of Three
void quickSort(vector<Bid>& v, int lo, int hi) {
    if (lo >= hi)
        return;

    int mid = lo + (hi - lo) / 2;

    // Sap xep 3 phan tu dau, giua, cuoi
    if (lessBid(v[mid], v[lo]))
        swap(v[mid], v[lo]);

    if (lessBid(v[hi], v[lo]))
        swap(v[hi], v[lo]);

    if (lessBid(v[hi], v[mid]))
        swap(v[hi], v[mid]);

    // Dua pivot ve cuoi
    swap(v[mid], v[hi]);

    Bid pivot = v[hi];

    int i = lo - 1;

    for (int j = lo; j < hi; j++) {
        if (!lessBid(pivot, v[j])) {
            i++;
            swap(v[i], v[j]);
        }
    }

    swap(v[i + 1], v[hi]);

    int pi = i + 1;

    quickSort(v, lo, pi - 1);
    quickSort(v, pi + 1, hi);
}

// Ham goi Quick Sort
void quickSortWrapper(vector<Bid>& v) {
    if (!v.empty()) {
        quickSort(v, 0, (int)v.size() - 1);
    }
}

// Kiem tra du lieu da tang dan chua
bool isSorted(const vector<Bid>& v) {
    for (int i = 1; i < (int)v.size(); i++) {
        if (lessBid(v[i], v[i - 1]))
            return false;
    }

    return true;
}

// Tao 100000 bid ngau nhien
vector<Bid> generateLargeData(int n) {
    vector<Bid> v;

    mt19937 rng(42);
    uniform_real_distribution<double> price(10.0, 100000.0);
    uniform_int_distribution<int> auction(1, 1000);

    for (int i = 0; i < n; i++) {
        Bid b;

        b.bidderId = "bidder" + to_string(i);
        b.amount = price(rng);
        b.timestamp = 1000000LL + i;
        b.auctionId = auction(rng);

        v.push_back(b);
    }

    return v;
}

// Driver
int main() {
    vector<Bid> original;

    cout << "========== AUCTIONHUB ==========" << endl;

    // Doc du lieu
    if (!loadBids("test_data/small.txt", original)) {
        cout << "Cannot open test_data/small.txt" << endl;
        cout << "Using built-in test data." << endl;

        original = {
            {"alice", 100.0, 1000, 1},
            {"bob", 102.5, 1005, 1},
            {"carol", 101.0, 1003, 1},
            {"dave", 103.0, 1010, 1}
        };
    }

    // TASK A
    cout << "\n========== TASK A: INSERTION SORT ==========" << endl;

    vector<Bid> a = original;
    insertionSort(a);
    printBids(a);

    // TASK B
    cout << "\n========== TASK B: SELECTION SORT ==========" << endl;

    vector<Bid> b = original;
    selectionSort(b);

    cout << "Top 3 Bidders:" << endl;

    for (int i = 0; i < min(3, (int)b.size()); i++) {
        cout << b[i].bidderId << " ";
    }

    cout << endl;

    // TASK C
    cout << "\n========== TASK C: INTERCHANGE SORT ==========" << endl;

    vector<Bid> c = original;
    interchangeSort(c);
    printBids(c);

    // TASK D
    cout << "\n========== TASK D: BUBBLE SORT ==========" << endl;

    vector<Bid> d = original;
    bubbleSortEarlyStop(d);
    printBids(d);

    // TASK D - Test du lieu da sap xep
    cout << "\nTest already sorted data:" << endl;

    vector<Bid> sortedTest = a;
    bubbleSortEarlyStop(sortedTest);

    // TASK D - Test du lieu dao nguoc
    cout << "\nTest reversed data:" << endl;

    vector<Bid> reversedTest = a;
    reverse(reversedTest.begin(), reversedTest.end());
    bubbleSortEarlyStop(reversedTest);

    // TASK E
    cout << "\n========== TASK E: QUICK SORT ==========" << endl;

    vector<Bid> largeData = generateLargeData(100000);

    // Luu du lieu lon
    ofstream output("test_data/large.txt");

    if (output) {
        for (const Bid& bid : largeData) {
            output << bid.bidderId << " "
                   << bid.amount << " "
                   << bid.timestamp << " "
                   << bid.auctionId << endl;
        }

        output.close();
    }

    auto start = high_resolution_clock::now();

    quickSortWrapper(largeData);

    auto stop = high_resolution_clock::now();

    auto duration = duration_cast<milliseconds>(stop - start);

    cout << "Number of bids: " << largeData.size() << endl;
    cout << "Quick Sort runtime: "
         << duration.count() << " ms" << endl;

    cout << "Sorting verification: ";

    if (isSorted(largeData))
        cout << "PASSED" << endl;
    else
        cout << "FAILED" << endl;

    cout << "\n========== PROGRAM FINISHED ==========" << endl;

    return 0;
}