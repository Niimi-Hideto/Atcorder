#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    multiset<int> a;
    int mn = (1 << 30), mx = 0;
    for (int i = 0; i < n; i++) {
        int tmp;
        cin >> tmp;

        mn = min(mn, tmp);
        mx = max(mx, tmp);

        a.insert(tmp);
    }

    vector<int> ans;
    multiset<int> b = a;
    while (b.size() > 0) {
        int x = *b.begin();
        if (b.size() == 1 && x == mx) {
            b.erase(b.find(x));
            break;
        }
        else if (b.size() == 1 && x != mx) {
            break;
        }

        b.erase(b.find(x));
        if (x != mx) {
            auto it = b.find(mx - x);
            if (it == b.end()) {
                break;
            }
            else {
                b.erase(b.find(mx - x));
            }
        }
    }
    if (b.size() == 0) {
        ans.push_back(mx);
    }

    multiset<int> c = a;
    while (c.size() > 0) {
        int x = *c.begin();

        if (c.size() == 1 && x == mx + mn) {
            c.erase(c.find(x));
            break;
        }
        else if (c.size() == 1 && x != mx + mn) {
            break;
        }

        c.erase(c.find(x));
        if (x != mx + mn) {
            auto it = c.find(mx + mn - x);
            if (it == c.end()) {
                break;
            }
            else {
                c.erase(c.find(mx + mn - x));
            }
        }
    }
    if (c.size() == 0) {
        ans.push_back(mx + mn);
    }

    for (int i = 0; i < (int)ans.size(); i++) {
        if (i >= 1) {
            cout << " ";
        }
        cout << ans.at(i);
    }
    cout << endl;
}

/* 改善点（変わる行だけ）

// ① 21〜72行目：2つの while は L が違うだけなので関数にする（main の前に置く）
//    s は値渡しなのでコピーされ、a は書き換わらない（21・47行目の b = a、c = a と同じ）
bool check(multiset<int> s, int L) {
    while (!s.empty()) {
        int x = *s.begin();
        s.erase(s.begin());          // ③ 先頭は begin() でそのまま消せる
        if (x == L) {
            continue;                // そのまま残った1本
        }
        auto it = s.find(L - x);
        if (it == s.end()) {
            return false;            // ② 相方がいない（残り1個のときもここに来るので、size == 1 の特別扱いはいらない）
        }
        s.erase(it);                 // ③ 見つけた it をそのまま使う
    }
    return true;
}

//    21〜72行目はこの2行になる
    if (check(a, mx)) {
        ans.push_back(mx);
    }
    if (check(a, mx + mn)) {
        ans.push_back(mx + mn);
    }
*/
