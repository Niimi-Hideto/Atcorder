#include <bits/stdc++.h>
using namespace std;

long long power(long long a, long long m) {
    long long num = 1, p = a;

    for (int i = 0; i < 60; i++) {
        if (((m - 2) >> i) & 1) {
            num = (num * p) % m;
        }

        p = (p * p) % m;
    }

    return num;
}

int main() {
    int n;
    long long p;
    cin >> n >> p;

    const long long m = 1000000007;

    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a.at(i);
        a.at(i) %= m;
    }

    map<long long, int> cnt;
    long long ans = 0;
    if (p == 0) {
        long long zero = 0;
        for (int i = 0; i < n; i++) {
            if (a.at(i) == 0) {
                zero++;
            }
        }

        ans = (zero * (zero - 1)) / 2 + zero * (n - zero);

    }
    else {
        for (int i = 0; i < n; i++) {
            if (a.at(i) == 0) {
                continue;
            }
            ans += cnt[(p * power(a.at(i), m)) % m];
            cnt[a.at(i)]++;
        }
    }
    cout << ans << endl;
}

/*
改善点（変わる行だけ）

// 1. power は「a の b 乗を m で割った余り」だけを返す（何乗するかは呼ぶ側で決める）
long long power(long long a, long long b, long long m) {
        if ((b >> i) & 1) {

// 2. 相手の値に名前を付けてから探す
            long long need = p * power(a.at(i), m - 2, m) % m;
            ans += cnt[need];
*/