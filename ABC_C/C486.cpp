#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;

    s = "x" + s;

    vector<vector<int>> remainder(k + 1);
    for (int i = 1; i <= n; i++) {
        if (s.at(i) == 'o') {
            remainder.at(i % k).push_back(i);
        }
    }

    int ans = 0;
    for (int i = 0; i < k; i++) {
        if ((int)remainder.at(i).size() == 0) continue;
        else if ((int)remainder.at(i).size() == 1) {
            ans++;
        }
        else {
            ans++;
            for (int j = 0; j < (int)remainder.at(i).size() - 1; j++) {
                if (remainder.at(i).at(j) != remainder.at(i).at(j + 1) - k) {
                    ans++;
                }
            }
        }
    }

    cout << ans << endl;
}

/* 改善点（変わる行だけ）

// ① 21〜31行目：要素が1個なら26行目のループは0回で終わるので、else if と else は同じ処理。空は20行目で飛ばしているので、これだけでいい
        ans++;
        for (int j = 0; j < (int)remainder.at(i).size() - 1; j++) {
            if (remainder.at(i).at(j) != remainder.at(i).at(j + 1) - k) {
                ans++;
            }
        }

// ② 11行目：i % k は 0〜k − 1 なので、大きさは k で足りる
    vector<vector<int>> remainder(k);

// ③ 11〜32行目：数えているのは「点灯していて、K個左が点灯していない（列の外も含む）ランプ」の数なので、グループに分けずに直接数えられる
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (s.at(i) == 'o' && (i <= k || s.at(i - k) == '.')) {
            ans++;
        }
    }
*/
