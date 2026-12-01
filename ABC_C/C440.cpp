#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    for (int tc = 0; tc < t; tc++) {
        int n, w;
        cin >> n >> w;

        int m = 2 * w;
        vector<long long> box(m);
        for (int i = 1; i <= n; i++) {
            long long c;
            cin >> c;

            box.at(i % m) += c;
        }

        long long sum = 0;
        for (int r = 0; r < w; r++) {
            sum += box.at(r);
        }

        long long ans = sum;
        for (int s = 0; s < m; s++) {
            ans = min(ans, sum);
            sum += box.at((s + w) % m) - box.at(s);
        }

        cout << ans << endl;
    }
}
