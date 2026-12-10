#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<pair<int, int>> dt(n + 1);
    for (int i = 1; i <= n; i++) {
        int t, d;
        cin >> t >> d;

        dt.at(i) = { d, t };
    }
    sort(dt.begin() + 1, dt.end());

    vector<vector<int>> dp(n + 1, vector<int>(1441));
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= 1440; j++) {
            dp.at(i).at(j) = dp.at(i - 1).at(j);

            if (j >= dt.at(i).second && dt.at(i).first >= j) {
                dp.at(i).at(j) = max(dp.at(i).at(j), dp.at(i - 1).at(j - dt.at(i).second) + 1);
            }
        }
    }

    int ans = 0;
    for (int i = 0; i <= 1440; i++) {
        ans = max(ans, dp.at(n).at(i));
    }

    cout << ans << endl;
}

/* 改善点（変わる行だけ）

// ① 19行目のあとに足す：.first / .second がどちらか分かりにくいので、名前を付けておく
            int d = dt.at(i).first, t = dt.at(i).second;

// ② 22〜23行目：①の名前を使い、条件は「j が t 以上 d 以下」の範囲として読める順に書く
            if (t <= j && j <= d) {
                dp.at(i).at(j) = max(dp.at(i).at(j), dp.at(i - 1).at(j - t) + 1);
            }
*/
