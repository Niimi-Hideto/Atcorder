#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> l(n + 1), p(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> l.at(i) >> p.at(i);
    }

    if (l.at(n) > n) {
        cout << -1 << endl;
        return 0;
    }

    const long long INF = 10000000000000;
    vector<vector<long long>> dp(n, vector<long long>(n + 1, INF));
    dp.at(0).at(1) = 0;
    for (int i = 1; i <= n - 1; i++) {
        for (int j = 1; j <= n; j++) {
            dp.at(i).at(j) = dp.at(i - 1).at(j);
            if (j > l.at(i)) {
                if (dp.at(i - 1).at(j - 1) != INF) {
                    dp.at(i).at(j) = min(dp.at(i).at(j), dp.at(i - 1).at(j - 1) + p.at(i));
                }
            }
        }
    }

    long long ans = dp.at(n - 1).at(l.at(n));
    if (ans == INF) {
        cout << -1 << endl;
    }
    else {
        cout << ans + p.at(n) << endl;
    }
}

/* 改善点（変わる行だけ）

// ① 18行目：10^13 は 0 の数を数え間違えやすく、最大 6000 × 10^9 = 6×10^12 に対してギリギリ。いつもの形をそのまま写す
    const long long INF = 1LL << 60;

// 参考（直さなくていい）
// ・dp は 6000 × 6001 × 8バイト ≒ 288MB。ABC は普通 1024MB なので通るが、256MB の問題なら MLE。DP の表を作る前に「要素数 × 8バイト」を計算しておく
// ・32行目でレベルちょうど l[n] だけ見ていいのは、レベルが l[n] より高くなっていても、最後に戦った1体をやめればレベルが1下がって体力も少なくて済むから
*/
