#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;

    cin >> n >> s;
    int i = n - 1;
    if (s.at(i) == '0') {
        while (s.at(i) == '0') {
            i--;
        }
        i++;
        s = s.substr(0, i);
    }

    i = 0;
    if (s.at(0) == '0') {
        while (s.at(i) == '0') {
            i++;
        }
        s = s.substr(i, s.size() - i);
    }

    int cnt = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s.at(i) == '1') {
            cnt++;
        }
    }

    int num = 0;
    for (int i = 0; i < cnt; i++) {
        if (s.at(i) == '0') {
            num++;
        }
    }

    int ans = num;
    for (int i = 1; i < (int)s.size() - cnt + 1; i++) {
        if (s.at(i + cnt - 1) == '0') {
            num++;
        }
        if (s.at(i - 1) == '0') {
            num--;
        }

        ans = min(ans, num);
    }

    cout << ans << endl;
}

/* 改善点（変わる行だけ）

// ①③ 9〜24行目：両端の 0 を切り取る処理は消す
//    長さ cnt の区間は S 全体で全部試しても答えは同じ（端の 0 を含む区間は 0 が多いだけで最小にならない）
//    外の i もいらなくなるので、ループ変数の i と名前がかぶらない

// ② 26〜31行目：1 の個数は count の1行で数えられる
    int cnt = count(s.begin(), s.end(), '1');

// ④ 33〜38行目：中身は「区間の中の 0 の数」なので名前は zeros に
    int zeros = 0;
    for (int i = 0; i < cnt; i++) {
        if (s.at(i) == '0') {
            zeros++;
        }
    }

// ①④ 40〜50行目：切り取らないので s.size() は n のまま。num → zeros
    int ans = zeros;
    for (int i = 1; i < n - cnt + 1; i++) {
        if (s.at(i + cnt - 1) == '0') {
            zeros++;
        }
        if (s.at(i - 1) == '0') {
            zeros--;
        }

        ans = min(ans, zeros);
    }

// （参考）端の 0 を切り取りたいときの短い書き方。今回は①の通り切り取らなくていい
//    9〜24行目の if は要らない（while は条件が最初から偽なら1回も回らない）
//    find は最初に出てくる位置、rfind は最後に出てくる位置を返す
//    ※見つからないと string::npos が返る。今回は 1 が必ずあるので大丈夫
    int l = s.find('1');   // 最初の '1' の位置
    int r = s.rfind('1');  // 最後の '1' の位置
    s = s.substr(l, r - l + 1);  // l から r までを取り出す
*/
