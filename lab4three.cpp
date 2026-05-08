#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

// Генератор Фибоначчи с запаздыванием
class LaggedFibonacciGenerator {
private:
    vector<unsigned int> state;
    int a, b;
    int op;
    unsigned int m;
    int index;
    
public:
    LaggedFibonacciGenerator(int lagA, int lagB, int operation, unsigned int mod, 
                              const vector<unsigned int>& initial) {
        a = lagA;
        b = lagB;
        op = operation;
        m = mod;
        
        int maxLag = max(a, b);
        state = initial;
        index = maxLag;
    }
    
    unsigned int next() {
        int idxA = index - a;
        int idxB = index - b;
        
        unsigned int valA = state[idxA];
        unsigned int valB = state[idxB];
        
        unsigned int result;
        
        switch (op) {
            case 0: // Сложение
                result = (valA + valB) % m;
                break;
            case 1: // Вычитание
                if (valA >= valB) {
                    result = (valA - valB) % m;
                } else {
                    result = (valA - valB + m) % m;
                }
                break;
            case 2: // Умножение
                result = (valA * valB) % m;
                break;
            case 3: // XOR
                result = (valA ^ valB) % m;
                break;
            default:
                result = 0;
        }
        
        state.push_back(result);
        index++;
        
        return result;
    }
    
    vector<unsigned int> generate(int n) {
        vector<unsigned int> result;
        for (int i = 0; i < n; i++) {
            result.push_back(next());
        }
        return result;
    }
    
    void printState() {
        cout << "Состояние генератора: ";
        for (size_t i = 0; i < state.size(); i++) {
            cout << state[i] << " ";
        }
        cout << endl;
    }
};

void printArray(const vector<unsigned int>& arr, const string& title) {
    cout << title << ": ";
    for (const auto& val : arr) {
        cout << val << " ";
    }
    cout << endl;
}

bool hasDuplicate(const vector<unsigned int>& arr, int& firstIndex, int& secondIndex) {
    for (size_t i = 0; i < arr.size(); i++) {
        for (size_t j = i + 1; j < arr.size(); j++) {
            if (arr[i] == arr[j]) {
                firstIndex = i;
                secondIndex = j;
                return true;
            }
        }
    }
    return false;
}

int main() {
    int a, b, op;
    unsigned int m;
    vector<unsigned int> initial;
    int n;
    
    // Ввод параметров
    cout << "Введите лаг a: ";
    cin >> a;
    
    cout << "Введите лаг b: ";
    cin >> b;
    
    cout << "Выберите операцию:" << endl;
    cout << "0 - сложение (+)" << endl;
    cout << "1 - вычитание (-)" << endl;
    cout << "2 - умножение (*)" << endl;
    cout << "3 - XOR (^)" << endl;
    cout << "Ваш выбор: ";
    cin >> op;
    
    cout << "Введите модуль m: ";
    cin >> m;
    
    int maxLag = max(a, b);
    cout << "Введите " << maxLag << " начальных значений: ";
    for (int i = 0; i < maxLag; i++) {
        unsigned int val;
        cin >> val;
        initial.push_back(val);
    }
    
    cout << "Введите количество генерируемых чисел N: ";
    cin >> n;
    
    // Вывод введённых параметров
    cout << "\n=== Введённые параметры ===" << endl;
    cout << "a = " << a << ", b = " << b << ", ";
    cout << "операция: ";
    switch (op) {
        case 0: cout << "+"; break;
        case 1: cout << "-"; break;
        case 2: cout << "*"; break;
        case 3: cout << "XOR"; break;
    }
    cout << ", m = " << m << endl;
    cout << "Начальные значения: ";
    for (auto val : initial) cout << val << " ";
    cout << endl;
    cout << "N = " << n << endl;
    
    // Создание генератора и генерация чисел
    LaggedFibonacciGenerator generator(a, b, op, m, initial);
    vector<unsigned int> numbers = generator.generate(n);
    
    cout << "\n=== Результат генерации ===" << endl;
    printArray(numbers, "Сгенерированные числа");
    generator.printState();
    
    // Проверка на повторяющиеся числа
    int firstIdx, secondIdx;
    if (hasDuplicate(numbers, firstIdx, secondIdx)) {
        cout << "\nОбнаружено повторяющееся число!" << endl;
        cout << "Число " << numbers[firstIdx] << " встречается на позициях " 
             << firstIdx << " и " << secondIdx << endl;
    } else {
        cout << "\nПовторяющихся чисел не обнаружено." << endl;
    }
    
    return 0;
}
