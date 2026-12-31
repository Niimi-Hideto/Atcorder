#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    for (int i = 0; i < t; i++) {
        int a, b, c;
        cin >> a >> b >> c;

        if (min(a, c) <= b) {
            cout << min({ a, b, c }) << endl;
        }
        else {
            int ans = 0;
            ans += b;

            a -= b;
            c -= b;

            if (max(a, c) > min(a, c) * 2) {
                ans += min(a, c);
            }
            else {
                ans += (a + c) / 3;
            }

            cout << ans << endl;
        }
    }
}

// 【改善版1】変わる行だけ（残ったA・Cの数は「Aの数・Cの数・全部÷3」の一番小さいもの）
// 22〜27行目
//             ans += min({ a, c, (a + c) / 3 });
//
// 【改善版2】Bも含めて最初から同じ式にする（12〜30行目の場合分けが要らなくなる）
// 9行目（a + b + c は最大3×10^9で int を超える）
//         long long a, b, c;
//
// 12〜30行目
//         cout << min({ a, c, (a + b + c) / 3 }) << endl;
