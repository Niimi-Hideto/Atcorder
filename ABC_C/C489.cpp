#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;

    vector<int> l(n), r(n);
    for (int i = 0; i < n; i++) {
        cin >> l.at(i) >> r.at(i);
    }

    sort(l.begin(), l.end());
    sort(r.begin(), r.end());

    for (int i = 0; i < q; i++) {
        int s, e;
        cin >> s >> e;

        int ans = 0;
        if (lower_bound(l.begin(), l.end(), e) != l.end()) {
            ans += n - (lower_bound(l.begin(), l.end(), e) - l.begin());
        }
        if (upper_bound(r.begin(), r.end(), s) != r.end()) {
            ans += (upper_bound(r.begin(), r.end(), s) - r.begin());
        }
        else if (r.at(n - 1) <= s) {
            ans += n;
        }

        cout << ans << endl;
    }
}

/*
改善点（変わる行だけ）

// 21〜29行目：if は要らない（end のときも式のままで 0 と n が出る）
        ans += n - (lower_bound(l.begin(), l.end(), e) - l.begin());  // L が E 以上の部屋
        ans += upper_bound(r.begin(), r.end(), s) - r.begin();        // R が S 以下の部屋
*/
