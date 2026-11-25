#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1000000007;

    int n;
    long long w, l, r;
    cin >> n >> w >> l >> r;

    // 西岸を地点0（位置0）、東岸を地点n + 1（位置w）として、足場と同じ配列に入れる
    vector<long long> x(n + 2);
    x.at(0) = 0;
    for (int i = 1; i <= n; i++) {
        cin >> x.at(i);
    }
    x.at(n + 1) = w;

    // dp[i]：地点iまで来る行き方の数
    // sum[i]：dp[0] + dp[1] + … + dp[i]（DPと一緒に伸ばす累積和）
    vector<long long> dp(n + 2), sum(n + 2);
    dp.at(0) = 1;
    sum.at(0) = 1;

    for (int i = 1; i <= n + 1; i++) {
        // 地点iに来られるのは、位置が x[i] - r 以上 x[i] - l 以下の地点（もらう向き）
        // lo：位置が x[i] - r 以上の最初の地点
        int lo = lower_bound(x.begin(), x.end(), x.at(i) - r) - x.begin();
        // hi：位置が x[i] - l 以下の最後の地点（x[i] - l より大きい最初の地点の1つ手前）
        int hi = upper_bound(x.begin(), x.end(), x.at(i) - l) - x.begin() - 1;

        // lo〜hi の dp の合計を、累積和の引き算1回で出す
        if (lo <= hi) {
            long long left = 0;
            if (lo >= 1) {
                left = sum.at(lo - 1);
            }
            dp.at(i) = (sum.at(hi) - left + MOD) % MOD;
        }

        // dp[i] が決まったので、累積和を1つ伸ばす
        sum.at(i) = (sum.at(i - 1) + dp.at(i)) % MOD;
    }

    cout << dp.at(n + 1) << endl;
}
