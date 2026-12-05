#include <bits/stdc++.h>
using namespace std;

int main() {
    double a, b;
    cin >> a >> b;

    int cnt = 0;
    double num = 0.0;
    for (int i = 0; i < 100; i++) {
        num += a;
        cnt++;

        if (num >= b) {
            break;
        }
        a /= 2;

        if (a < 1 && b - num >= 1) {
            cout << -1 << endl;
            return 0;
        }
    }

    cout << (num >= b ? cnt : -1) << endl;
}

/* 改善点（変わる行だけ）

// ① 6行目のあとに足す：総和は A × (1 + 1/2 + 1/4 + …) で 2A に届かないので、B ≥ 2A なら最初に -1 で終わり
    if (b >= 2 * a) {
        cout << -1 << endl;
        return 0;
    }

// ② 10〜23行目：①のあとは必ずどこかで B 以上になるので、B 以上になるまで足すだけ（19〜22行目の判定はいらない）
    while (num < b) {
        num += a;
        cnt++;
        a /= 2;
    }

// ③ 25行目：-1 の場合はもう①で出しているので、そのまま出す
    cout << cnt << endl;
*/
