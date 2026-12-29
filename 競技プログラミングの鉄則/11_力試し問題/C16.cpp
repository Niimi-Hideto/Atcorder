#include <bits/stdc++.h>
using namespace std;

// ===== 自分で書いていたコード（出発時刻順に見て、空港ごとに「到着時刻 + K, 乗った本数」を全部push_backしていた） =====
// int main() {
//     long long n, m, k;
//     cin >> n >> m >> k;
//
//     vector<tuple<long long, long long, int, int>> plane;
//     for (int i = 0; i < m; i++) {
//         long long a, s, b, t;
//         cin >> a >> s >> b >> t;
//
//         plane.push_back({ s, t, a, b });
//     }
//     sort(plane.begin(), plane.end());
//
//     int ans = 0;
//     vector<vector<pair<long long, int>>> arrived(n + 1);
//     for (int i = 0; i < m; i++) {
//         long long a, b, s, t;
//         tie(s, t, a, b) = plane.at(i);
//
//         if (arrived.at(a).size() == 0) {
//             arrived.at(b).push_back({ t + k, 1 });
//             ans = max(ans, 1);
//         }
//         else {
//             bool ok = false;
//
//             for (auto data : arrived.at(a)) {
//                 if (data.first <= s) {
//                     ok = true;
//
//                     if (arrived.at(b).at(data.second - 1).first > t + k) {
//                         arrived.at(b).at(data.second - 1) = { t + k, data.second + 1 };
//                     }
//                     arrived.at(b).push_back({ t + k, data.second + 1 });
//                     ans = max(ans, data.second + 1);
//                 }
//             }
//
//             if (!ok) {
//                 arrived.at(b).push_back({ t + k, 1 });
//                 ans = max(ans, 1);
//             }
//         }
//     }
//
//     cout << ans << endl;
// }

// ===== 答え（出発と乗り継ぎ準備完了を「出来事」にして時刻順に処理。フライトごと・空港ごとに最大値1つだけ持つ） =====
int main() {
    int n, m;
    long long k;
    cin >> n >> m >> k;

    vector<int> a(m), b(m);
    vector<long long> s(m), t(m);
    for (int i = 0; i < m; i++) {
        cin >> a.at(i) >> s.at(i) >> b.at(i) >> t.at(i);
    }

    // 出来事 {時刻, 種類, フライト番号}。種類は 0 = 乗り継ぎ準備完了, 1 = 出発
    // 同じ時刻なら種類0（準備完了）が先に来るので、ちょうど間に合う乗り継ぎもできる
    vector<tuple<long long, int, int>> events;
    for (int i = 0; i < m; i++) {
        events.push_back({ s.at(i), 1, i });          // 出発
        events.push_back({ t.at(i) + k, 0, i });      // 到着してK分たった＝次に乗れるようになる
    }
    sort(events.begin(), events.end());

    vector<int> dp(m, 0);        // dp[i] = フライトiで終わる乗り方の最大本数
    vector<int> best(n + 1, 0);  // best[x] = 今の時刻までに空港xで乗り継ぎできるようになったdpの最大
    int ans = 0;

    for (auto [time, type, i] : events) {
        if (type == 1) {
            // 出発：空港a[i]で今乗り継げる中の最大につなげる（誰もいなければ1本目）
            dp.at(i) = best.at(a.at(i)) + 1;
            ans = max(ans, dp.at(i));
        }
        else {
            // 乗り継ぎ準備完了：空港b[i]で、これ以降の出発に使えるようにする
            best.at(b.at(i)) = max(best.at(b.at(i)), dp.at(i));
        }
    }

    cout << ans << endl;
}
