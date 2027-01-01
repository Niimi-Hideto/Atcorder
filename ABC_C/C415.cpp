#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    for (int tc = 0; tc < t; tc++) {
        int n;
        string s;
        cin >> n >> s;

        int full = (1 << n) - 1;             // 全部入りの状態（n桁が全部1）
        vector<bool> ok(full + 1, false);    // ok.at(mask)：状態maskに安全にたどり着けるか
        ok.at(0) = true;                     // 空の瓶からスタート

        for (int mask = 0; mask <= full; mask++) {
            if (!ok.at(mask)) continue;      // たどり着けない状態からは進めない

            for (int k = 0; k < n; k++) {
                if ((mask >> k) & 1) continue;   // 薬品k+1はもう入っている

                int next = mask | (1 << k);      // 薬品k+1を足した状態
                if (s.at(next - 1) == '0') {     // 状態nextはSのnext文字目（添字はnext-1）
                    ok.at(next) = true;
                }
            }
        }

        if (ok.at(full)) cout << "Yes" << endl;
        else cout << "No" << endl;
    }
}