#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <map>

using namespace std;

// ==================== ЧАСТЬ 1 ====================
template<typename Generator>
vector<int> generateArray(int n, int minVal, int maxVal, Generator& gen) {
    uniform_int_distribution<int> dist(minVal, maxVal);
    vector<int> arr(n);
    for (auto& val : arr) {
        val = dist(gen);
    }
    return arr;
}

void printArray(const vector<int>& arr, const string& title) {
    cout << title << ": ";
    for (const auto& val : arr) {
        cout << val << " ";
    }
    cout << endl;
}

// ==================== ЧАСТЬ 2 ====================
pair<int, vector<int>> findLongestDecreasing(const vector<int>& arr) {
    if (arr.empty()) return {0, {}};
    
    int maxLen = 1;
    int currentLen = 1;
    int bestStart = 0;
    
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] < arr[i - 1]) {
            currentLen++;
            if (currentLen > maxLen) {
                maxLen = currentLen;
                bestStart = i - currentLen + 1;
            }
        } else {
            currentLen = 1;
        }
    }
    
    vector<int> sequence(arr.begin() + bestStart, arr.begin() + bestStart + maxLen);
    return {maxLen, sequence};
}

// ==================== ЧАСТЬ 3 ====================
double calculateAverage(const vector<int>& arr) {
    if (arr.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& val : arr) {
        sum += val;
    }
    return sum / arr.size();
}

vector<int> getElementsLessThanAverage(const vector<int>& arr, double average) {
    vector<int> result;
    for (const auto& val : arr) {
        if (val < average) {
            result.push_back(val);
        }
    }
    return result;
}

// ==================== ЧАСТЬ 4 ====================
void shiftLeft(vector<int>& arr, int k) {
    if (arr.empty()) return;
    k = k % arr.size();
    if (k == 0) return;
    rotate(arr.begin(), arr.begin() + k, arr.end());
}

// ==================== ЧАСТЬ 5 ====================
void sortDescending(vector<int>& arr) {
    sort(arr.begin(), arr.end(), greater<int>());
}

pair<int, int> findMostFrequent(const vector<int>& arr) {
    if (arr.empty()) return {0, 0};
    
    map<int, int> freq;
    for (const auto& val : arr) {
        freq[val]++;
    }
    
    int mostFrequentNum = arr[0];
    int maxCount = 0;
    
    for (const auto& [num, count] : freq) {
        if (count > maxCount) {
            maxCount = count;
            mostFrequentNum = num;
        }
    }
    
    return {mostFrequentNum, maxCount};
}

// ==================== MAIN ====================
int main() {
    ranlux24_base gen(chrono::steady_clock::now().time_since_epoch().count());
    
    // ========== ПУНКТ 1 ==========
    int n1 = 15;
    cout << "1. Исходный массив (n = " << n1 << ", диапазон [150, 300])" << endl;
    vector<int> arr1 = generateArray(n1, 150, 300, gen);
    printArray(arr1, "Массив");
    
    // ========== ПУНКТ 2 ==========
    cout << "\n2. Самая длинная непрерывная убывающая последовательность" << endl;
    auto [len, sequence] = findLongestDecreasing(arr1);
    cout << "Длина последовательности: " << len << endl;
    printArray(sequence, "Элементы последовательности");
    
    // ========== ПУНКТ 3 ==========
    cout << "\n3. Элементы меньше среднего арифметического" << endl;
    double avg = calculateAverage(arr1);
    cout << "Среднее арифметическое: " << avg << endl;
    vector<int> lessThanAvg = getElementsLessThanAverage(arr1, avg);
    cout << "Количество элементов меньше среднего: " << lessThanAvg.size() << endl;
    printArray(lessThanAvg, "Элементы");
    
    // ========== ПУНКТ 4 ==========
    cout << "\n4. Сдвиг массива влево на 2 позиции" << endl;
    cout << "Исходный массив: ";
    printArray(arr1, "");
    shiftLeft(arr1, 2);
    printArray(arr1, "После сдвига влево на 2");
    
    // ========== ПУНКТ 5 ==========
    int n2 = 25;
    cout << "\n5. Массив для частотного анализа (n = " << n2 << ", диапазон [100, 120])" << endl;
    vector<int> arr2 = generateArray(n2, 100, 120, gen);
    printArray(arr2, "Исходный массив");
    
    sortDescending(arr2);
    printArray(arr2, "Отсортированный по убыванию");
    
    auto [mostFrequentNum, count] = findMostFrequent(arr2);
    cout << "Наиболее часто встречающееся число: " << mostFrequentNum 
         << " (встречается " << count << " раз)" << endl;
    
    return 0;
}
