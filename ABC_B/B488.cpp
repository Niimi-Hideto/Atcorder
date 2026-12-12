#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    set<char> c;
    for (int i = 0; i < s.size(); i++) {
        c.insert(s.at(i));
    }

    string ans = "";
    for (char x : c) {
        ans = ans + x;
    }

    cout << ans << endl;
}

/* 改善点（変わる行だけ）

// ②③ 8〜11行目：中身は「出てきた文字の集合」なので名前は used に。添字は使わないので範囲for文で
    set<char> used;
    for (char ch : s) {
        used.insert(ch);
    }

// ③ 14行目：②の名前に合わせる
    for (char x : used) {

// ① 15行目：後ろに1文字足すだけなら += でいい
        ans += x;
*/
