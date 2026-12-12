#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;

        g.at(u).push_back(v);
    }

    int ans = 1000;
    for (int i = 0; i < (1 << n); i++) {

        set<int> left, right;
        for (int j = 0; j < n; j++) {
            if ((i >> j) & 1) {
                left.insert(j + 1);
            }
            else {
                right.insert(j + 1);
            }
        }

        int cnt = 0;
        for (int i = 1; i <= n; i++) {
            for (int x : g.at(i)) {
                if (left.count(i) == left.count(x)) {
                    cnt++;
                }
            }
        }

        ans = min(ans, cnt);
    }

    cout << ans << endl;
}

/* 改善点（変わる行だけ）

// ② 8〜14行目：やるのは「辺を1本ずつ見て、両端が同じグループか」だけなので、隣接リストではなく辺をそのまま持つ
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges.at(i).first >> edges.at(i).second;
    }

// ④ 16行目：辺を全部消せば必ず二部グラフになるので、m から始める
    int ans = m;

// ① 19〜27行目：set はいらないので消す（頂点 v のグループは (i >> (v − 1)) & 1 でその場で分かる。right は使っていなかった）

// ①②③ 29〜36行目：辺 M 本を1重ループで見る。ループ変数も外の i（ビット）と別の名前に
        int cnt = 0;
        for (int k = 0; k < m; k++) {
            int u = edges.at(k).first, v = edges.at(k).second;
            // 両端が同じグループなら、その辺は消すしかない
            if (((i >> (u - 1)) & 1) == ((i >> (v - 1)) & 1)) {
                cnt++;
            }
        }
*/
