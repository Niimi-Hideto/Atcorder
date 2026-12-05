#include <bits/stdc++.h>
using namespace std;

int main() {
    double a, b;
    cin >> a >> b;

    cout << (a * 2.54 > b ? 'A' : 'B') << endl;
}

/* 改善点（変わる行だけ）

// 5行目・8行目：両辺を 100 倍すれば int のまま比べられる（2.54 は double で正確に表せないので、誤差で逆転しないかを考えなくて済む）
    int a, b;
    cout << (a * 254 > b * 100 ? 'A' : 'B') << endl;
*/
