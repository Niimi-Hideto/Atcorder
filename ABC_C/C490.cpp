#include <bits/stdc++.h>
using namespace std;

int main() {
    int w;
    vector<string> s(2);
    cin >> w >> s.at(0) >> s.at(1);

    s.at(0) = "#" + s.at(0);
    s.at(1) = "#" + s.at(1);

    vector<vector<int>> dp(w + 1, vector<int>(2));
    for (int i = 1; i <= w; i++) {
        for (int j = 0; j < 2; j++) {
            dp.at(i).at(j) = dp.at(i - 1).at(j);

            if (s.at(j).at(i) != '#') {
                dp.at(i).at(j) = max(dp.at(i).at(j), dp.at(i - 1).at((j + 1) % 2) + 1);
            }
            else {
                dp.at(i).at(j) = max(dp.at(i).at(j), dp.at(i - 1).at((j + 1) % 2));
            }
        }
    }

    cout << max(dp.at(w).at(0), dp.at(w).at(1)) << endl;
}

// 【改善版】15〜22行目（列iに置かない場合を最初に1行で入れ、elseをなくす。(j + 1) % 2 → 1 - j）
//             dp.at(i).at(j) = max(dp.at(i - 1).at(0), dp.at(i - 1).at(1));   // 列iには置かない
//
//             if (s.at(j).at(i) == '.') {
//                 dp.at(i).at(j) = max(dp.at(i).at(j), dp.at(i - 1).at(1 - j) + 1);   // (j, i)に置く
//             }