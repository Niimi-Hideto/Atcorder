#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<int> l(n), r(n);
    for (int i = 0; i < n; i++) {
        cin >> l.at(i) >> r.at(i);
    }

    const int T = 86400;   // 時刻の最大

    // ① 左から貪欲：終わる時刻の早い順に、出られるなら出る
    vector<pair<int, int>> by_end(n);
    for (int i = 0; i < n; i++) {
        by_end.at(i) = { r.at(i), l.at(i) };   // {終わり, 始まり}
    }
    sort(by_end.begin(), by_end.end());

    vector<int> left_cnt(T + 1, 0);   // 累積和のあと：left_cnt[t] = 時刻tまでに終わる会議だけで出られる最大
    int last_end = -1000000;          // 最後に出た会議の終わり（最初はまだない）
    for (auto [re, le] : by_end) {
        if (le >= last_end + k) {     // 前の会議からK秒以上空いていれば出る
            left_cnt.at(re)++;        // 時刻reに終わる会議に1つ出た
            last_end = re;
        }
    }
    for (int t = 1; t <= T; t++) {
        left_cnt.at(t) += left_cnt.at(t - 1);   // 前からの累積和
    }

    // ② 右から貪欲：始まる時刻の遅い順に、出られるなら出る
    vector<pair<int, int>> by_start(n);
    for (int i = 0; i < n; i++) {
        by_start.at(i) = { l.at(i), r.at(i) };  // {始まり, 終わり}
    }
    sort(by_start.begin(), by_start.end());
    reverse(by_start.begin(), by_start.end());  // 遅い順にする

    vector<int> right_cnt(T + 1, 0);  // 累積和のあと：right_cnt[t] = 時刻t以降に始まる会議だけで出られる最大
    int last_start = 1000000;         // 最後に出た会議の始まり（最初はまだない）
    for (auto [ls, rs] : by_start) {
        if (rs + k <= last_start) {   // 後ろの会議までK秒以上空いていれば出る
            right_cnt.at(ls)++;
            last_start = ls;
        }
    }
    for (int t = T - 1; t >= 0; t--) {
        right_cnt.at(t) += right_cnt.at(t + 1); // 後ろからの累積和
    }

    // ③ 会議ごとに「前側の最大 + 1 + 後側の最大」
    for (int i = 0; i < n; i++) {
        int before = 0;
        int after = 0;
        if (l.at(i) - k >= 0) {
            before = left_cnt.at(l.at(i) - k);   // L_i − Kまでに終わる会議
        }
        if (r.at(i) + k <= T) {
            after = right_cnt.at(r.at(i) + k);   // R_i + K以降に始まる会議
        }
        cout << before + 1 + after << endl;
    }
}

// ===== 自分で書いていたコード（全体で1回だけ貪欲をして、選ばれた会議はattend、それ以外はattend − 1） =====
// int main() {
//     int n, k;
//     cin >> n >> k;
//
//     vector<tuple<int, int, int>> meeting_original;
//     for (int i = 0; i < n; i++) {
//         int l, r;
//         cin >> l >> r;
//
//         meeting_original.push_back({ r, l, (i + 1) });
//     }
//     vector<tuple<int, int, int>> meeting = meeting_original;
//     sort(meeting.begin(), meeting.end());
//
//     set<int> attended;
//     int attend = 1;
//     int last = get<0>(meeting.at(0)) + k;
//     attended.insert(get<2>(meeting.at(0)));
//
//     for (int i = 1; i < n; i++) {
//         int l, r, num;
//         tie(r, l, num) = meeting.at(i);
//
//         if (l >= last) {
//             attend++;
//             last = r + k;
//             attended.insert(num);
//         }
//     }
//
//     for (int i = 0; i < n; i++) {
//         if (attended.count(i + 1) == 1) {
//             cout << attend << endl;
//         }
//         else {
//             cout << attend - 1 << endl;
//         }
//     }
// }
