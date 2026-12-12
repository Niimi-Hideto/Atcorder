#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, t, u;
    cin >> s >> t >> u;

    bool ans = true;
    bool ok = false;
    for (int i = 0; i < 2; i++) {
        if (u.at(0) == s.at(i)) {
            ok = true;
        }
    }

    if (!ok) {
        ans = false;
    }

    ok = false;
    for (int i = 0; i < 2; i++) {
        if (u.at(1) == t.at(i)) {
            ok = true;
        }
    }

    if (!ok) {
        ans = false;
    }

    cout << (ans ? "Yes" : "No") << endl;
}

/* 改善点（変わる行だけ）

// ①② 8〜29行目：長さ2と決まっているので、ループを使わず || で「どちらかと同じか」を書く
//    S と T で同じ形の判定を2回書いていたのが、1行ずつになる。フラグも ans と ok の使い回しがなくなる
    bool ok1 = (u.at(0) == s.at(0) || u.at(0) == s.at(1));  // U の1文字目が S にあるか
    bool ok2 = (u.at(1) == t.at(0) || u.at(1) == t.at(1));  // U の2文字目が T にあるか

// ③ 31行目：両方そろえば Yes
    cout << (ok1 && ok2 ? "Yes" : "No") << endl;
*/
