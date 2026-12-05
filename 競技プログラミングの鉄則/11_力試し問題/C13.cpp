#include <bits/stdc++.h>
using namespace std;

// a の b 乗を m で割った余り（繰り返し二乗法）
long long power(long long a, long long b, long long m) {
    long long ans = 1;
    for (int i = 0; i < 30; i++) {
        if ((b >> i) & 1) {
            ans = ans * a % m;
        }
        a = a * a % m;
    }
    return ans;
}

int main() {
    long long n, p;
    cin >> n >> p;

    const long long m = 1000000007;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a.at(i);

        a.at(i) %= m;
    }

    long long ans = 0;
    if (p == 0) {
        // 積が 0 になるのは、少なくとも片方が 0 のとき
        long long zero = 0;
        for (int i = 0; i < n; i++) {
            if (a.at(i) == 0) {
                zero++;
            }
        }
        // 0 どうしのペア ＋ 0 と 0 以外のペア
        ans = zero * (zero - 1) / 2 + zero * (n - zero);
    }
    else {
        // cnt[x]：ここまでに見たカードのうち、値が x のものの枚数
        map<long long, long long> cnt;
        for (int i = 0; i < n; i++) {
            // 0 は何を掛けても 0 なので、p にはならない
            if (a.at(i) != 0) {
                // 相手に必要な値 = p ÷ a = p × a^(m−2)
                long long need = p * power(a.at(i), m - 2, m) % m;
                if (cnt.count(need)) {
                    ans += cnt.at(need);
                }
            }
            cnt[a.at(i)]++;
        }
    }

    cout << ans << endl;
}
