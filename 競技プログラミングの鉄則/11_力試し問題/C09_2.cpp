#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a.at(i);
    }

    vector<vector<long long>> dp(n + 1, vector<long long>(2));
    for (int i = 1; i <= n; i++) {
        dp.at(i).at(0) = max(dp.at(i - 1).at(0), dp.at(i - 1).at(1));
        dp.at(i).at(1) = max(dp.at(i - 1).at(0) + a.at(i), dp.at(i - 1).at(1));
    }

    cout << max(dp.at(n).at(0), dp.at(n).at(1)) << endl;
}

/* 改善点（変わる行だけ）

// 16行目：dp[i][1] は「i 日目に勉強したときの最大」
//    max の2つ目 dp[i - 1][1]（前の日に勉強して i 日目は休む）は i 日目に勉強していないので、15行目の dp[i][0] にもう入っている
//    答えは変わらないが、dp[i][1] の中身に「休んだ」場合が混ざるので外す
        dp.at(i).at(1) = dp.at(i - 1).at(0) + a.at(i);
*/
