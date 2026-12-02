#include <bits/stdc++.h>
using namespace std;

long long power(long long w, long long m) {
    long long num = 7;

    long long ans = 12;
    for (long long i = 0; i < 60; i++) {
        if (((w - 1) >> i) & 1) {
            ans = (ans * num) % m;
        }

        num = (num * num) % m;
    }

    return ans;
}

int main() {
    long long w;
    cin >> w;

    const long long m = 1000000007;

    cout << power(w, m) << endl;
}

/* 改善点（変わる行だけ）

// ① 4〜17行目：power（累乗）という名前なので、中身も「a の b 乗を m で割った余り」だけにする（7 と 12 は関数の外へ）
long long power(long long a, long long b, long long m) {
    long long ans = 1;
    for (int i = 0; i < 60; i++) {
        if ((b >> i) & 1) {
            ans = (ans * a) % m;
        }
        a = (a * a) % m;
    }
    return ans;
}

//    25行目：問題の式「12 × 7^(W − 1)」がそのまま main に出る
    cout << 12 * power(7, w - 1, m) % m << endl;
*/
