#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, x, y;
    cin >> n >> x >> y;

    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a.at(i);
    }

    long long mn = 0, mx = (1LL << 60);
    for (int i = 0; i < n; i++) {
        mn = max(mn, a.at(i) * x);
        mx = min(mx, a.at(i) * y);

        if (mn > mx) {
            cout << -1 << endl;
            return 0;
        }
    }

    long long ans = 0;
    for (int i = 0; i < n; i++) {
        if ((mx - (a.at(i) * x)) % (y - x) != 0) {
            cout << -1 << endl;
            return 0;
        }
        ans += (mx - (a.at(i) * x)) / (y - x);
    }

    cout << ans << endl;
}

/* 改善点（変わる行だけ）

// ① 13行目：mn は max で更新する「総重量の下限」、mx は min で更新する「総重量の上限」なので、中身に合わせた名前にする
//    （以降の mn → low、mx → high も同じように置き換える）
    long long low = 0, high = (1LL << 60);

// ② 18〜21行目：low は増えるだけ、high は減るだけなので、途中で low > high なら最後も low > high。ループの外で1回だけ判定する
    for (int i = 0; i < n; i++) {
        low = max(low, a.at(i) * x);
        high = min(high, a.at(i) * y);
    }
    if (low > high) {
        cout << -1 << endl;
        return 0;
    }

// ③ 24〜31行目：同じ式（mx - a.at(i) * x と y - x）を2回書かず、変数に入れて1回にする
    long long d = y - x;
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        long long diff = high - a.at(i) * x;
        if (diff % d != 0) {
            cout << -1 << endl;
            return 0;
        }
        ans += diff / d;
    }
*/
