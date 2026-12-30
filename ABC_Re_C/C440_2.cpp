#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    for (int test = 0; test < t; test++) {
        int n, w;
        cin >> n >> w;

        int W = 2 * w;
        vector<long long> c(2 * w);
        for (int i = 1; i <= n; i++) {
            int tmp;
            cin >> tmp;

            c.at(i % W) += tmp;
        }

        // x = 1 を最初に計算
        long long mn = 0;
        for (int i = 0; i < W; i++) {
            if ((i + 1) % W < w) {
                mn += c.at(i);
            }
        }

        // 残りを計算
        long long tmp = mn;
        for (int i = 2; i <= 2 * w; i++) {
            tmp -= c.at((W - i + w) % W);
            tmp += c.at(W - i);

            mn = min(mn, tmp);
        }

        cout << mn << endl;
    }
}

// 【改善版】変わる行だけ（W → period、ループ内の tmp → sum に名前を変える）
// 12〜13行目（2 * w も period にそろえる）
//         int period = 2 * w;
//         vector<long long> c(period);
//
// 18行目
//             c.at(i % period) += tmp;
//
// 23〜24行目
//         for (int i = 0; i < period; i++) {
//             if ((i + 1) % period < w) {
//
// 30〜33・35行目
//         long long sum = mn;
//         for (int i = 2; i <= period; i++) {
//             sum -= c.at((period - i + w) % period);
//             sum += c.at(period - i);
//             mn = min(mn, sum);
