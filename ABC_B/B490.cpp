#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) {
        cin >> a.at(i);
    }
    for (int i = 0; i < n; i++) {
        cin >> b.at(i);
    }

    int ans = 0;
    for (int i = 0; i < n; i++) {
        int cnt = 0;
        for (int k = 0; k < n; k++) {
            if (a.at(k) == b.at((i + k) % n)) {
                cnt++;
            }
        }
        ans = max(ans, cnt);
    }

    cout << ans << endl;
}