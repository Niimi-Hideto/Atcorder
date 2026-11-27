#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;

    vector<long long> ans;
    for (long long i = 1; i * i < n; i++) {
        if (n % i == 0) {
            ans.push_back(i);
            ans.push_back(n / i);
        }
    }

    sort(ans.begin(), ans.end());
    for (long long x : ans) {
        cout << x << endl;
    }
}

/* 改善点（変わる行だけ）

// ① 9行目：i * i < n だと、i * i == n になる i（N が平方数のときの √N）がループに入らない
//    N = 36 なら 6 が抜け、N = 1 なら何も出力されない
    for (long long i = 1; i * i <= n; i++) {
//    12行目：i * i == n のときは i と n / i が同じ数なので、1回だけ入れる
            if (i != n / i) {
                ans.push_back(n / i);
            }

// ② 8行目：中身は「約数の一覧」なので名前を合わせる（11・12・16・17行目の ans も同じ）
    vector<long long> divisors;
*/
