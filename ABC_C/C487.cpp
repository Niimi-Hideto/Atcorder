#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<vector<int>> a(n + 2, vector<int>(n + 2, -1));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a.at(i).at(j);
        }
    }

    vector<int> dx = { 1, -1,  0,  0 };
    vector<int> dy = { 0,  0,  1, -1 };
    vector<vector<bool>> visited(n + 2, vector<bool>(n + 2));
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> q;
    visited.at(1).at(1) = true;
    q.push({ 1,{ 1, 1 } });

    while (!q.empty()) {
        int i = q.top().second.first, j = q.top().second.second;
        int cnt = q.top().first;
        visited.at(i).at(j) = true;
        q.pop();

        for (int d = 0; d < 4; d++) {
            int di = i + dx.at(d);
            int dj = j + dy.at(d);

            if (a.at(di).at(dj) != -1 && !visited.at(di).at(dj)) {
                if ((cnt + 1) % 2 == 0) {
                    if (a.at(di).at(dj) < a.at(i).at(j)) {
                        visited.at(di).at(dj) = true;
                        q.push({ cnt + 1 ,{ di, dj } });
                        if (di == n && dj == n) {
                            cout << cnt + 1 << endl;
                            return 0;
                        }
                    }
                }
                else {
                    if (a.at(di).at(dj) > a.at(i).at(j)) {
                        visited.at(di).at(dj) = true;
                        q.push({ cnt + 1 ,{ di, dj } });
                        if (di == n && dj == n) {
                            cout << cnt + 1 << endl;
                            return 0;
                        }
                    }
                }
            }
        }
    }

    cout << -1 << endl;
}

/* 改善点（変わる行だけ）

// ① 18行目：1マス進むごとに必ず +1 なので、ふつうの queue（BFS）で食べた数の少ない順に取り出せる
//    priority_queue（ダイクストラ法）が要るのは、進むコストがバラバラなとき
    queue<pair<int, pair<int, int>>> q;

// ① 23〜24行目：queue は top() ではなく front()
        int i = q.front().second.first, j = q.front().second.second;
        int cnt = q.front().first;

// ② 25行目：visited は push するとき（35・45行目）に true にしているので消す
//    代わりに、右下の判定を取り出したところで1回だけする（N = 1 で左上 = 右下のときも 1 が出る。今は -1 を出すバグ）
        if (i == n && j == n) {
            cout << cnt << endl;
            return 0;
        }

// ③ 33〜52行目：if と else は比べる向きが違うだけなので、「進めるか」を1つの bool にまとめる
//    右下の判定は②でしているので、37〜40行目・47〜50行目もいらない
                // 偶数番目なら直前より小さく、奇数番目なら直前より大きく
                bool ok;
                if ((cnt + 1) % 2 == 0) {
                    ok = a.at(di).at(dj) < a.at(i).at(j);
                }
                else {
                    ok = a.at(di).at(dj) > a.at(i).at(j);
                }

                if (ok) {
                    visited.at(di).at(dj) = true;
                    q.push({ cnt + 1, { di, dj } });
                }
*/
