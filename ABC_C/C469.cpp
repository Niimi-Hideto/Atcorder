#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;

    s = "a" + s;
    vector<int> pre_x(n + 1);
    vector<int> pre_o(n + 1);
    for (int i = 1; i <= n; i++) {
        pre_x.at(i) = pre_x.at(i - 1);
        pre_o.at(i) = pre_o.at(i - 1);
        if (s.at(i) == 'o') {
            pre_o.at(i)++;
        }
        else {
            pre_x.at(i)++;
        }
    }

    for (int l = 1; l <= n; l++) {
        auto it = lower_bound(pre_x.begin(), pre_x.end(), pre_x.at(l) + pre_o.at(l));
        if (it == pre_x.end()) {
            cout << n << endl;
        }
        else {
            cout << it - pre_x.begin() << endl;
        }
    }
}

/* 改善点（変わる行だけ）

// ① 24行目：1〜l 文字目は o か x のどちらかなので、pre_x[l] + pre_o[l] は必ず l
        auto it = lower_bound(pre_x.begin(), pre_x.end(), l);
//    pre_o は使わなくなるので、11・14行目と 15〜17行目は消す（else も外して if (s.at(i) == 'x') pre_x.at(i)++; に）

// ② 10〜31行目：やっていることは「l 個目の x の位置を探す」なので、x の位置を前から集めておけば二分探索もいらない（O(N)）
    vector<int> pos;
    for (int i = 1; i <= n; i++) {
        if (s.at(i) == 'x') {
            pos.push_back(i);
        }
    }
    for (int l = 1; l <= n; l++) {
        if (l <= (int)pos.size()) {
            cout << pos.at(l - 1) << endl;
        }
        else {
            cout << n << endl;
        }
    }
*/
