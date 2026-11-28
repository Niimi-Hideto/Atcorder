#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;

    for (int i = 0; i < n; i++) {
        if (s.at(i) == 'A') {
            cout << "Alpha";
        }
        else if (s.at(i) == 'B') {
            cout << "Bravo ";
        }
        if (s.at(i) == 'C') {
            cout << "Charlie";
        }

        if (i != n - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

/* 改善点（変わる行だけ）

// ① 14行目：空白は20〜22行目で出すので、ここには付けない（B の後だけ空白が2つになっていた）
            cout << "Bravo";

// ② 16行目：13行目と同じ else if にそろえて、「3つのうち1つ」だと分かる形にする
        else if (s.at(i) == 'C') {
*/
