#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    set<pair<int, int>> s;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        if (a > b) {
            s.insert({ b, a });
        }
        else {
            s.insert({ a, b });
        }
    }

    cout << s.size() << endl;
}

/*
改善点（変わる行だけ）

// 13〜18行目：先に小さい順にそろえて、insert は1回だけ書く
        if (a > b) {
            swap(a, b);
        }
        s.insert({ a, b });

// または1行で
        s.insert({ min(a, b), max(a, b) });
*/
