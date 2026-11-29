#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;

    int mn = 0;
    // int num = 0;
    // vector<int> block(n + 1), cnt(q + 1), pre_cnt(q + 1);
    vector<int> block(n + 1), cnt(q + 2);
    cnt.at(0) = n;
    for (int i = 0; i < q; i++) {
        int type;
        cin >> type;

        if (type == 1) {
            int x;
            cin >> x;

            block.at(x)++;
            cnt.at(block.at(x))++;
            // cnt.at(block.at(x) - 1)--;

            // pre_cnt.at(cnt.at(block.at(x))) = pre_cnt.at(cnt.at(block.at(x) - 1)) + 1;
            // pre_cnt.at(cnt.at(block.at(x) - 1))--;

            // if (cnt.at(mn) <= 0) {
            if (cnt.at(mn + 1) == n) {
                mn++;
            }
            // num++;
        }
        else {
            int y;
            cin >> y;

            if (y + mn <= q) {
                cout << cnt.at(y + mn) << endl;
            }
            else {
                cout << 0 << endl;
            }
        }
    }
}
