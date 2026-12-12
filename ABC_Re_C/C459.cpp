#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;

    int low = 0;
    vector<int> cnt(n + 1);
    vector<int> block(q + 1);
    for (int i = 0; i < q; i++) {
        int type;
        cin >> type;

        if (type == 1) {
            int x;
            cin >> x;

            cnt.at(x)++;
            block.at(cnt.at(x))++;

            if (block.at(cnt.at(x)) == n) low = cnt.at(x);
        }
        else {
            int y;
            cin >> y;

            if (y + low > q) {
                cout << 0 << endl;
                continue;
            }
            cout << block.at(y + low) << endl;
        }
    }
}

/* 改善点（変わる行だけ）

// ① 9〜10行目：名前を中身に合わせる（今は2つが逆に近い）
//    height.at(x)：マス x に積んだブロックの数（取り除く前の数）
//    cnt.at(h)：ブロックが h 個以上積まれたマスの数
    vector<int> height(n + 1);
    vector<int> cnt(q + 1);

// ② 19〜22行目：①の名前に置き換える
            height.at(x)++;
            cnt.at(height.at(x))++;

            if (cnt.at(height.at(x)) == n) low = height.at(x);

// ③ 32行目：①の名前に置き換える
            cout << cnt.at(y + low) << endl;
*/
