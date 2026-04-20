#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace chrono;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int partitionQS(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partitionQS(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void bucketSort(vector<int>& arr) {
    int count[10] = {0};

    for (int x : arr) {
        count[x]++;
    }

    int index = 0;
    for (int i = 0; i <= 9; i++) {
        while (count[i]--) {
            arr[index++] = i;
        }
    }
}

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int val) {
    if (!root) return new Node(val);
    if (val < root->val)
        root->left = insert(root->left, val);
    else
        root->right = insert(root->right, val);
    return root;
}

void inorder(Node* root, vector<int>& result) {
    if (!root) return;
    inorder(root->left, result);
    result.push_back(root->val);
    inorder(root->right, result);
}

int main() {
    const int N = 100000;

    vector<int> base(N);
    for (int i = 0; i < N; i++) {
        base[i] = rand() % 10;
    }

    vector<int> arr;

    // bubelkowe sort
    arr = base;
    auto start = high_resolution_clock::now();
    bubbleSort(arr);
    auto end = high_resolution_clock::now();
    cout << "Bubble Sort: "
         << duration_cast<milliseconds>(end - start).count()
         << " ms\n";

    // insert sort
    arr = base;
    start = high_resolution_clock::now();
    insertionSort(arr);
    end = high_resolution_clock::now();
    cout << "Insertion Sort: "
         << duration_cast<milliseconds>(end - start).count()
         << " ms\n";

    // quick sort
    arr = base;
    start = high_resolution_clock::now();
    quickSort(arr, 0, arr.size() - 1);
    end = high_resolution_clock::now();
    cout << "Quick Sort: "
         << duration_cast<milliseconds>(end - start).count()
         << " ms\n";



    // kubelkowe sort
    arr = base;
    start = high_resolution_clock::now();
    bucketSort(arr);
    end = high_resolution_clock::now();
    cout << "kubelkowe : "
         << duration_cast<milliseconds>(end - start).count()
         << " ms\n";

    // bst sort
    arr = base;
    start = high_resolution_clock::now();
    Node* root = nullptr;
    for (int x : arr) {
        root = insert(root, x);
    }
    vector<int> result;
    inorder(root, result);
    end = high_resolution_clock::now();
    cout << "bst Sort: "
         << duration_cast<milliseconds>(end - start).count()
         << " ms\n";

    return 0;
}
