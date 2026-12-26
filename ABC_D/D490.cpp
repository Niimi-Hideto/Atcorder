// コンテスト前に公開したコードを使用: https://github.com/Niimi-Hideto/Atcorder/blob/main/競技プログラミングの鉄則/09_グラフアルゴリズム/A63.cpp

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, y;
    cin >> n >> m >> y;

    vector<int> p(9);
    for (int i = 1; i <= 8; i++) {
        cin >> p.at(i);
    }

    vector<vector<pair<int, int>>> g(n + 1);
    for (int i = 1; i <= m; i++) {
        int u, v, c;
        cin >> u >> v >> c;

        g.at(u).push_back({ v, c });
        g.at(v).push_back({ u, c });
    }

    long long ans = (1LL << 60);
    for (int i = 0; i < (1 << 8); i++) {
        int cost = 0;
        for (int j = 0; j < 8; j++) {
            if ((i >> j) & 1) {
                cost += p.at(j + 1);
            }
        }

        if (cost > y) continue;

        vector<int> visited(n + 1, -1);
        visited.at(1) = 0;
        queue<pair<int, int>> q;
        q.push({ 1, 0 });

        while (!q.empty()) {
            int pos = q.front().first;
            q.pop();

            for (pair<int, int> x : g.at(pos)) {
                if ((i >> (x.second - 1)) & 1) {
                    if (visited.at(x.first) == -1) {
                        visited.at(x.first) = visited.at(pos) + 1;
                        q.push(x);
                    }
                }
            }
        }

        if (visited.at(n) != -1) {
            ans = min(ans, (long long)visited.at(n));
        }
    }

    cout << (ans == (1LL << 60) ? -1 : ans) << endl;
}

// 【改善版】変わる行だけ
// 24行目（答えは最大N − 1なのでint。届かなければ-1のまま）
//     int ans = -1;
//
// 37〜38行目（キューには地点だけ入れる。距離はvisitedに入っている）
//         queue<int> q;
//         q.push(1);
//
// 41行目
//             int pos = q.front();
//
// 44〜48行目（構造化束縛で名前を付ける。pushするのは行き先だけ）
//             for (auto [to, color] : g.at(pos)) {
//                 if ((i >> (color - 1)) & 1) {
//                     if (visited.at(to) == -1) {
//                         visited.at(to) = visited.at(pos) + 1;
//                         q.push(to);
//
// 54〜56行目
//         if (visited.at(n) != -1) {
//             if (ans == -1 || visited.at(n) < ans) {
//                 ans = visited.at(n);
//             }
//         }
//
// 59行目
//     cout << ans << endl;
