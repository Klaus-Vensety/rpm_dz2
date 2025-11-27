#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int knap(int i, int w, vector<int>& weights, vector<int>& values, vector<vector<int>>& memo) {
    if (i < 0 || w == 0) {
        return 0;
    }

    if (memo[i][w] != -1) {
        return memo[i][w];
    }

    int ответ;
    if (weights[i] > w) {
        ответ = knap(i - 1, w, weights, values, memo);
    }
    else {
        int без_неё = knap(i - 1, w, weights, values, memo);
        int с_ней = values[i] + knap(i - 1, w - weights[i], weights, values, memo);
        ответ = max(без_неё, с_ней);
    }

    memo[i][w] = ответ;
    return ответ;
}

int main() {
    vector<int> weights = { 1, 3, 4, 5 };
    vector<int> values = { 1, 4, 5, 7 };
    int max_w = 7;
    int n = weights.size();

    vector<vector<int>> memo(n, vector<int>(max_w + 1, -1));

    int max_cena = knap(n - 1, max_w, weights, values, memo);

    cout << "Максимальная цена: " << max_cena << endl;

    return 0;
}