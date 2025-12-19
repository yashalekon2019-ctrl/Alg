#include <iostream>
#include <chrono>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;
vector<int> insertion_sort(vector<int> vec) {
    int n = vec.size();
    for (int i = 1; i < n;i++) { 
        int k = vec[i];
        int j = i - 1; 
        while (j >= 0 and vec[j] > k) { 
            vec[j + 1] = vec[j];
            j = j - 1;
        }
        vec[j + 1] = k;

    }
    return vec;
}
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;


    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }

    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }

    if (largest != i) {
        swap(arr[i], arr[largest]);

        heapify(arr, n, largest);
    }
}


void heapSort(vector<int>& arr) {
    int n = arr.size();


    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }

    for (int i = n - 1; i > 0; i--) {

        swap(arr[0], arr[i]);

        heapify(arr, i, 0);
    }
}







int main() {
    setlocale(LC_ALL, "ru");
    int sp[] = { 10,20,50,100,200,500,1000,2000,5000,10000 };
    const int iterations = 1000;
    std::ifstream file("TextFile1.txt");

    if (!file.is_open()) {
        std::cout << "Ошибка: не удалось открыть файл!" << std::endl;
        return 1;
    }
    for (int i : sp) {
        chrono::nanoseconds t1(0);
        chrono::nanoseconds t2(0);
        for (int j = 0;j < iterations;j++) {
            std::string line;
            vector<int> v;
            vector<int> v2;

            getline(file, line);

            std::stringstream ss(line);
            int value;

            while (ss >> value) {
                v.push_back(value);
                v2.push_back(value);
            }
            auto start = chrono::high_resolution_clock::now();
            insertion_sort(v);
            auto end = chrono::high_resolution_clock::now();
            t1 += end - start;

            start = chrono::high_resolution_clock::now();
            heapSort(v2);
            end = chrono::high_resolution_clock::now();
            t2 += end - start;
        }
        cout << i << " ";
        double avg1 = t1.count() / 1e9 / iterations; // nanoseconds -> seconds
        double avg2 = t2.count() / 1e9 / iterations;
        cout << avg1 << " " << avg2 << endl;
    }


    return 0;
}
