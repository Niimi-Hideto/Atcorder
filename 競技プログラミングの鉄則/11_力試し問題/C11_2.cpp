#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a.at(i);
    }

    int cnt = 0;
    double middle;
    vector<int> ans;
    double left = 1.0, right = 1000000000.0;
    int num = 0;
    while (left < right && num < 100) {
        num++;
        middle = (left + right) / 2;

        cnt = 0;
        for (int i = 0; i < n; i++) {
            cnt += (int)(a.at(i) / middle);
        }

        if (cnt > k) {
            left = middle;
        }
        else if (cnt < k) {
            right = middle;
        }
        else {
            break;
        }
    }
    for (int i = 0; i < n; i++) {
        ans.push_back(a.at(i) / middle);
    }

    for (int i = 0; i < n; i++) {
        cout << ans.at(i);
        if (i != n - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

/* 改善点（変わる行だけ）

// ① 17〜19行目：回数を決めたループは for で書く（小数では left < right で終わらないので、その条件もいらない）。17行目の num も消す
    for (int t = 0; t < 100; t++) {

// ② 37〜46行目：ans に入れてから出すだけなので、直接出す。切り捨ては 24行目と同じく (int) と書いて見えるようにする。15行目の ans も消す
    for (int i = 0; i < n; i++) {
        cout << (int)(a.at(i) / middle);
        if (i != n - 1) {
            cout << " ";
        }
    }

// ③ 13行目：cnt は毎回 0 から数えるだけなので、13行目を消して 22行目で宣言する（middle は 38行目でも使うので外のまま）
        int cnt = 0;
*/
