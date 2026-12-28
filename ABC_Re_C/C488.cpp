#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;

    cin >> n >> s;

    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (s.at(i) == '1') {
            cnt++;
        }
    }

    int one = 0;
    for (int i = 0; i < cnt; i++) {
        if (s.at(i) == '1') {
            one++;
        }
    }

    int mx = one;
    for (int i = 1; i < n - cnt + 1; i++) {
        if (s.at(i - 1) == '1') {
            one--;
        }
        if (s.at(i + cnt - 1) == '1') {
            one++;
        }

        mx = max(mx, one);
    }

    cout << cnt - mx << endl;
}

// 【改善版】変わる行だけ（cnt → k、one → in_window に名前を変える）
// 10〜15行目（1の個数はcountで1行）
//     int k = count(s.begin(), s.end(), '1');
//
// 17〜18・20行目
//     int in_window = 0;
//     for (int i = 0; i < k; i++) {
//             in_window++;
//
// 24〜25・27・29〜30・33行目
//     int mx = in_window;
//     for (int i = 1; i < n - k + 1; i++) {
//             in_window--;
//         if (s.at(i + k - 1) == '1') {
//             in_window++;
//         mx = max(mx, in_window);
//
// 36行目
//     cout << k - mx << endl;
