#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, a, b;
    string s;

    cin >> n >> a >> b >> s;
    // s += "x" + s;
    s = "x" + s;                 // 先頭にダミーを1文字足して、1文字目をs.at(1)にする

    vector<int> pre_a(n + 1), pre_b(n + 1);
    for (int i = 1; i <= n; i++) {
        pre_a.at(i) = pre_a.at(i - 1);
        pre_b.at(i) = pre_b.at(i - 1);

        if (s.at(i) == 'a') {
            pre_a.at(i)++;
        }
        else {
            pre_b.at(i)++;
        }
    }

    long long ans = 0;
    // int j = 1;
    int j = 0;                   // bの境目：OKなxはj〜i−1（x = l − 1）
    int k = 0;                   // aの境目：OKなxは0〜k−1
    for (int i = 1; i <= n; i++) {          // i = 右端r
        // if (pre_a.at(i) - pre_a.at(j) < a) {
        //     continue;
        // }

        // x = kでもaがA個以上あるなら、kを右に進める
        while (k < i && pre_a.at(i) - pre_a.at(k) >= a) {
            k++;
        }

        // x = jだとbがB個以上あるなら、jを右に進める
        while (pre_b.at(i) - pre_b.at(j) >= b) {
            // if (i == j) {
            //     break;
            // }
            j++;
        }

        // if (pre_a.at(i) - pre_a.at(j) >= a) {
        //     ans += pre_a.at(i) - pre_a.at(j) - a + 1;
        // }
        if (k > j) {
            ans += k - j;        // 両方OKなxはj〜k−1の範囲で、k−j個
        }
    }

    cout << ans << endl;
}
