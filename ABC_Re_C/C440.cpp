#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    for (int test = 0; test < t; test++) {
        int n, w;
        cin >> n >> w;

        vector<long long> mod_sum(2 * w);
        for (int i = 1; i <= n; i++) {
            long long c;
            cin >> c;

            mod_sum.at(i % (2 * w)) += c;
        }

        long long tmp = 0;
        for (int i = 0; i < w; i++) {
            tmp += mod_sum.at(i);
        }
        long long ans = tmp;

        for (int i = 1; i < 2 * w; i++) {
            tmp -= mod_sum.at(i - 1);                 // 外れる箱
            tmp += mod_sum.at((i - 1 + w) % (2 * w)); // 入る箱

            ans = min(ans, tmp);
        }

        cout << ans << endl;
    }
}
