#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, A, B;
    string s;

    cin >> n >> A >> B >> s;
    s = "x" + s;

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


    // long long ans = 0;
    // int j = 1;
    // for (int i = 2; i <= n; i++) {
    //     if (pre_a.at(i) - pre_a.at(j) <= A) continue;
    //
    //     if (pre_b.at(i) - pre_b.at(j) > B) {
    //         while (s.at(j) == 'a' && i > j) {
    //             j++;
    //         }
    //         j++;
    //     }
    //
    //     if (pre_a.at(i) - pre_a.at(j) >= A && pre_b.at(i) - pre_b.at(j) < B) {
    //         ans++;
    //         while ((i != n && s.at(i + 1) != 'B') || (s.at(i + 1) == 'B' && pre_b.at(i + 1) - pre_b.at(j) > B)) {
    //             i++;
    //             ans++;
    //         }
    //         while (pre_a.at(i) - pre_a.at(j + 1) >= A) {
    //             j++;
    //             ans++;
    //         }
    //     }
    // }

    // 答えは最大で N(N+1)/2 ≈ 4.5×10^10 なので long long
    long long ans = 0;

    // ra：l〜r に a が A 個以上入る、一番左の r（なければ n + 1）
    // rb：l〜r に b が B 個以上入る、一番左の r（なければ n + 1）
    int ra = 0, rb = 0;
    for (int l = 1; l <= n; l++) {
        // l が右に動くと区間が短くなるので、ra・rb は左に戻らない（右に進めるだけ）
        while (ra <= n && pre_a.at(ra) - pre_a.at(l - 1) < A) {
            ra++;
        }
        while (rb <= n && pre_b.at(rb) - pre_b.at(l - 1) < B) {
            rb++;
        }

        // r は ra 以上（a が A 個以上）かつ rb 未満（b が B 個未満）
        // その個数 rb − ra をまとめて足す（1 個ずつ数えない）
        if (rb > ra) {
            ans += rb - ra;
        }
    }

    cout << ans << endl;
}
