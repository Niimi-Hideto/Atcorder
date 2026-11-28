#include <bits/stdc++.h>
using namespace std;

void dfs(int pos, vector<vector<int>>& g, vector<bool>& visited) {
    for (int nex : g.at(pos)) {
        if (!visited.at(nex)) {
            visited.at(nex) = true;
            dfs(nex, g, visited);
        }
    }
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= m; i++) {
        int a, b;
        cin >> a >> b;

        g.at(a).push_back(b);
        g.at(b).push_back(a);
    }

    vector<bool> visited(n + 1);
    visited.at(1) = true;

    dfs(1, g, visited);
    bool ok = true;
    for (int i = 1; i <= n; i++) {
        if (!visited.at(i)) {
            ok = false;
        }
    }
    for (int i = 1; i <= n; i++) {
        if (g.at(i).size() != 2) {
            ok = false;
            break;
        }
    }

    cout << (ok ? "Yes" : "No") << endl;
}

/* 改善点（変わる行だけ）

// ① 31〜41行目：どちらも「1〜n を見て、条件に合わなければ ok = false」なので、|| でつないで1つのループにする
//    （今は1つ目のループにだけ break がない）
    for (int i = 1; i <= n; i++) {
        if (!visited.at(i) || g.at(i).size() != 2) {
            ok = false;
            break;
        }
    }

// ② 訪問済みの印は dfs の最初で付ける。7行目と27行目の2か所で付けなくて済み、呼び出し側の付け忘れもなくなる
//    5行目の前に入れる
    visited.at(pos) = true;
//    7行目・27行目は消す
*/
