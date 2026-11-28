#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    set<int> s;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;

        s.insert(a);
    }

    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;

        s.erase(x);
        s.insert(y);
    }

    for (int x : s) {
        cout << x << " ";
    }
}

/* 改善点（変わる行だけ）

// ① 26行目の後：最後に改行を1回出す
    cout << endl;
*/
