#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<string> s(n);
    vector<int> t(n);
    for (int i = 0; i < n; i++) {
        cin >> s.at(i) >> t.at(i);
    }

    int cnt = 0;
    string ans;
    for (int i = 0; i <= 9999; i++) {
        bool ok = true;
        string tmp = to_string(i);
        while (tmp.size() < 4) {
            tmp = "0" + tmp;
        }

        for (int j = 0; j < n; j++) {
            int same = 0;
            for (int k = 0; k < 4; k++) {
                if (s.at(j).at(k) == tmp.at(k)) {
                    same++;
                }
            }
            if (t.at(j) == 1 && same != 4) {
                ok = false;
                break;
            }
            else if (t.at(j) == 2 && same != 3) {
                ok = false;
                break;
            }
            else if (t.at(j) == 3 && same > 2) {
                ok = false;
                break;
            }
        }

        if (ok) {
            cnt++;
            ans = tmp;
        }
    }

    if (cnt == 1) {
        cout << ans << endl;
    }
    else {
        cout << "Can't Solve" << endl;
    }
}

/* 改善点（変わる行だけ）

// 30〜41行目：3つの分岐が全部 ok = false; break; なので、条件を || でつないで1つの if にまとめる
            if ((t.at(j) == 1 && same != 4) || (t.at(j) == 2 && same != 3) || (t.at(j) == 3 && same > 2)) {
                ok = false;
                break;
            }
*/
