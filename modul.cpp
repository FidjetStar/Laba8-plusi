#include "h.h"
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <limits>
#include <iomanip>
#include <algorithm>

void BackRec() {
    using namespace std;
    string filename;
    cout << "Введите название файла, который хотетит открыть " << endl;
    cin >> filename;
    cin.ignore();
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Не удалось открыть файл\n";
        return;
    }
    int N;
    fin >> N; 
    int Z;
    fin >> Z;

    vector<int> c(N + 1), d(N + 1);
    for (int i = 1; i <= N; i++) fin >> c[i]; // индекс с 1 чтобы номера совпадали с условием
    for (int i = 1; i <= N; i++) fin >> d[i];

    // dp[i][w] — макс. ценность
    vector<vector<int>> dp(N + 1, vector<int>(Z + 1, 0)); // таблица строки = количество предметов, столбцы = увеличение объема рюкзака на единицу, вся матрица заполнена нулями

    for (int i = 1; i <= N; i++) { // перебираем предметы 
        for (int w = 0; w <= Z; w++) { // перебираем веса
            dp[i][w] = dp[i - 1][w]; // если не берем новый предмет то остается старая макс ценность
            if (w >= c[i]) { // если текущий вес рюкзака больше чем вес i-ого предмета (можно ли положить)
                dp[i][w] = max(dp[i][w], dp[i - 1][w - c[i]] + d[i]);
            }
        }
    }
    int w = Z;
    vector<int> items;

    for (int i = N; i >= 1; i--) {
        if (w >= c[i] && dp[i][w] == dp[i - 1][w - c[i]] + d[i]) { // предмет был взят 
            items.push_back(i);
            w -= c[i];
        }
    }
    int totalWeight = 0, totalValue = dp[N][Z];
    for (int i : items) totalWeight += c[i];
    cout << "Ответ:\n";
    cout << "Номера предметов: ";
    for (int i : items) cout << i << " ";
    cout << "\nСуммарный вес: " << totalWeight;
    cout << "\nОбщая ценность: " << totalValue << endl;
    fin.close();
}




void Solve(std::vector<std::vector<int>>& a, std::vector<std::vector<int>>& b, int N) {
    b[N - 1][N - 1] = a[N - 1][N - 1];
    for (int j = N - 2; j >= 0; j--) {
        b[N - 1][j] = b[N - 1][j + 1] + a[N - 1][j];
    }
    for (int i = N - 2; i >= 0; i--) {
        b[i][N - 1] = b[i + 1][N - 1] + a[i][N - 1];
    }
    for (int i = N - 2; i >= 0; i--) {
        for (int j = N - 2; j >= 0; j--) {
            int max = (b[i + 1][j] > b[i][j + 1]) ? b[i + 1][j] : b[i][j + 1];
            b[i][j] = max + a[i][j];
        }
    }
}

void HomeDyn3() {
    using namespace std;
    string filename;
    cout << "Введите название файла, который хотетит открыть " << endl;
    cin >> filename;
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Не удалось открыть файл\n";
        return;
    }
    int N;
    fin >> N;
    if (N <= 1 || N >= 80) {
        cout << "N должно быть 1 < N < 80\n";
        return;
    }
    vector<vector<int>> osnov(N, vector<int>(N));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            fin >> osnov[i][j];
        }
    }
    fin.close();
    vector<vector<int>> dop(N, vector<int>(N, 0));
    Solve(osnov, dop, N);
    string filename1;
    cout << "Введите название файла, в который хотите записать " << endl;
    cin >> filename1;
    cin.ignore();
    ofstream fin1(filename1);
    if (!fin1.is_open()) {
        cout << "Не удалось открыть файл\n";
        return;
    }
    fin1 << dop[0][0] << "\n";
    string path;
    int i = 0, j = 0;
    while (i < N - 1 || j < N - 1) {
        if (i == N - 1) {          // Достигли последней строки - можно только вправо (L)
            path += 'L';
            j++;
        } 
        else if (j == N - 1) {   // Достигли последнего столбца - можно только вниз (U)
            path += 'U';
            i++;
        } 
        else {
            if (dop[i + 1][j] > dop[i][j + 1]) {
                path += 'U';  // Вниз
                i++;
            } 
            else {
                path += 'L';  // Вправо
                j++;
            }
        }
    }
    reverse(path.begin(), path.end());
    fin1 << path;
    fin1.close();
    cout << "Результат записан в " << filename1 << endl;
}

void HomeDyn15() {
    using namespace std;
    int K, N;
    cout << "Введите систему счисления" << endl;
    cin >> K;
    cout << "Введите количество разрядов" << endl;
    cin >> N;
    if (N + K >= 26 || N >= 20 || N <= 1 || K < 2 || K > 10) {
        cout << "Неправильный ввод" << endl;
    }
    vector<long long> dp0(N+1), dp1(N+1), dp2(N+1), dp3(N+1);
    
    dp0[1] = K-1;  // первая цифра не ноль
    dp1[1] = 1;    // первая цифра ноль
    dp2[1] = 0;    // два нуля
    dp3[1] = 0;    // три нуля
    
    for (int i = 2; i <= N; i++) {
        dp0[i] = (dp0[i-1] + dp1[i-1] + dp2[i-1]) * (K-1);
        dp1[i] = dp0[i-1];
        dp2[i] = dp1[i-1];
        dp3[i] = dp2[i-1] + dp3[i-1] * K;
    }
    
    long long total_without_3_zeros = dp0[N] + dp1[N] + dp2[N];
    long long total_all = total_without_3_zeros + dp3[N];
    
    // Для проверки: total_all должно быть K^N
    cout << total_without_3_zeros << endl;
    // tz из исходного кода — это dp3[N]
    cout << dp3[N] << endl;
}

