#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, w, l, r;
    cin >> n >> w >> l >> r;
    const long long m = 1000000007;

    vector<int> x(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> x.at(i);
    }
    x.push_back(w);

    vector<long long> sum(n + 2);
    sum.at(0) = 1;
    vector<long long> dp(n + 2);
    dp.at(0) = 1;

    for (int i = 1; i <= n + 1; i++) {
        sum.at(i) = sum.at(i - 1);

        int low = lower_bound(x.begin(), x.end(), x.at(i) - r) - x.begin();
        int high = (upper_bound(x.begin(), x.end(), x.at(i) - l) - x.begin()) - 1;

        if (high == -1) continue;

        if (low == 0) {
            dp.at(i) = sum.at(high);
        }
        else {
            dp.at(i) = sum.at(high) - sum.at(low - 1);
        }

        if (dp.at(i) < 0) dp.at(i) += m;

        sum.at(i) += dp.at(i);
        sum.at(i) %= m;
    }

    cout << dp.at(n + 1) % m << endl;
}

/* 改善点（変わる行だけ）

// ① 15〜16行目：累積和を1つずらす。sum.at(i) ＝ dp[0]〜dp[i − 1] の合計（ふつうの累積和と同じ形）
//    sum.at(0) は 0 のまま、sum.at(1) ＝ dp[0] ＝ 1
    vector<long long> sum(n + 3);
    sum.at(1) = 1;

// ② 21行目：sum は 37〜38行目でまとめて作るので消す

// ③ 26〜33行目：dp[low]〜dp[high] の合計は、いつも sum[high + 1] − sum[low] の1行
//    範囲が空のとき（high = −1 など）も 0 になるので、continue と low == 0 の場合分けが要らない
        dp.at(i) = sum.at(high + 1) - sum.at(low);

// ④ 37〜38行目：①に合わせて、次のマスに作る
        sum.at(i + 1) = (sum.at(i) + dp.at(i)) % m;

// ⑤ 41行目：dp は35行目のあと必ず 0 以上 m 未満なので、% m は要らない
    cout << dp.at(n + 1) << endl;
*/
