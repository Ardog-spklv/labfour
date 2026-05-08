#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

bool isNumber(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void inputData(int& n, vector<string>& names, vector<vector<int>>& votes) {
    // Ввод количества кандидатов
    cout << "Введите количество кандидатов: ";
    while (true) {
        string input;
        cin >> input;
        if (!isNumber(input)) {
            cout << "Ошибка! Введите число: ";
            clearInput();
            continue;
        }
        n = stoi(input);
        if (n >= 2) break;
        cout << "Ошибка! Количество кандидатов должно быть не менее 2: ";
    }
    
    // Ввод имён кандидатов
    names.resize(n);
    cout << "\nВведите имена кандидатов:\n";
    for (int i = 0; i < n; i++) {
        cout << "Кандидат " << i + 1 << ": ";
        cin >> names[i];
    }
    
    // Ввод количества групп избирателей
    int groups;
    cout << "\nВведите количество групп избирателей с одинаковыми предпочтениями: ";
    while (true) {
        string input;
        cin >> input;
        if (!isNumber(input)) {
            cout << "Ошибка! Введите число: ";
            clearInput();
            continue;
        }
        groups = stoi(input);
        if (groups >= 1) break;
        cout << "Ошибка! Введите положительное число: ";
    }
    
    int total = 0;
    
    // Ввод предпочтений для каждой группы
    for (int g = 0; g < groups; g++) {
        int cnt;
        cout << "\nГруппа " << g + 1 << ", количество избирателей: ";
        while (true) {
            string input;
            cin >> input;
            if (!isNumber(input)) {
                cout << "Ошибка! Введите число: ";
                clearInput();
                continue;
            }
            cnt = stoi(input);
            if (cnt >= 1) break;
            cout << "Ошибка! Введите положительное число (>= 1): ";
        }
        
        cout << "Введите ранжирование кандидатов (от предпочтительного к менее предпочтительному):\n";
        cout << "Доступные кандидаты: ";
        for (const auto& name : names) {
            cout << name << " ";
        }
        cout << endl;
        
        vector<int> order(n);
        vector<bool> used(n, false);
        
        for (int pos = 0; pos < n; pos++) {
            string candidateName;
            cout << "Место " << pos + 1 << ": ";
            cin >> candidateName;
            
            int idx = -1;
            for (int i = 0; i < n; i++) {
                if (names[i] == candidateName) {
                    idx = i;
                    break;
                }
            }
            
            if (idx == -1 || used[idx]) {
                cout << "Ошибка! Неверное имя кандидата или кандидат уже выбран. Повторите ввод.\n";
                pos--;
                continue;
            }
            
            order[pos] = idx;
            used[idx] = true;
        }
        
        for (int i = 0; i < cnt; i++) {
            votes.push_back(order);
        }
        total += cnt;
    }
    
    cout << "\nВсего избирателей: " << total << endl;
}

vector<int> calcBorda(int n, const vector<vector<int>>& votes) {
    vector<int> scores(n, 0);
    for (const auto& v : votes) {
        int pos = 0;
        for (int c : v) {
            scores[c] += n - 1 - pos;
            pos++;
        }
    }
    return scores;
}

int getBordaWinner(const vector<int>& scores) {
    int w = 0;
    for (size_t i = 1; i < scores.size(); i++) {
        if (scores[i] > scores[w]) w = i;
    }
    return w;
}

vector<vector<int>> calcMatrix(int n, const vector<vector<int>>& votes) {
    vector<vector<int>> matrix(n, vector<int>(n, 0));
    for (const auto& v : votes) {
        for (size_t a = 0; a < v.size(); a++) {
            for (size_t b = a + 1; b < v.size(); b++) {
                matrix[v[a]][v[b]]++;
            }
        }
    }
    return matrix;
}

int getCondorcetWinner(int n, const vector<vector<int>>& matrix) {
    for (int i = 0; i < n; i++) {
        bool wins = true;
        for (int j = 0; j < n; j++) {
            if (i != j && matrix[i][j] <= matrix[j][i]) {
                wins = false;
                break;
            }
        }
        if (wins) return i;
    }
    return -1;
}

void printMatrix(int n, const vector<string>& names, const vector<vector<int>>& matrix) {
    cout << "\nМатрица парных сравнений:\n";
    cout << "     ";
    for (const auto& name : names) {
        cout << name << " ";
    }
    cout << endl;
    for (int i = 0; i < n; i++) {
        cout << names[i] << ": ";
        for (int j = 0; j < n; j++) {
            if (i == j) {
                cout << "X  ";
            } else {
                cout << matrix[i][j] << "  ";
            }
        }
        cout << endl;
    }
}

void printResults(int n, const vector<string>& names, const vector<int>& borda, 
                  int bordaW, int condorcetW, const vector<vector<int>>& matrix) {
    
    cout << "\nРЕЗУЛЬТАТЫ ГОЛОСОВАНИЯ" << endl;
    
    cout << "\nМЕТОД БОРДА:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "   " << names[i] << ": " << borda[i] << " очков" << endl;
    }
    cout << "Победитель: " << names[bordaW] << endl;
    
    cout << "\nМЕТОД КОНДОРСЕ:" << endl;
    printMatrix(n, names, matrix);
    
    if (condorcetW != -1) {
        cout << "\nПобедитель по Кондорсе: " << names[condorcetW] << endl;
    } else {
        cout << "\nПобедитель по Кондорсе не определён (парадокс Кондорсе)" << endl;
    }
    
    if (condorcetW != -1 && names[bordaW] != names[condorcetW]) {
        cout << "\nМетоды дали разных победителей!" << endl;
    }
}

int main() {
    int n;
    vector<string> names;
    vector<vector<int>> votes;
    
    inputData(n, names, votes);
    
    if (votes.empty()) {
        cout << "Нет корректных данных!\n";
        return 1;
    }
    
    vector<int> borda = calcBorda(n, votes);
    int bordaW = getBordaWinner(borda);
    
    vector<vector<int>> matrix = calcMatrix(n, votes);
    int condorcetW = getCondorcetWinner(n, matrix);
    
    printResults(n, names, borda, bordaW, condorcetW, matrix);
    
    return 0;
}
