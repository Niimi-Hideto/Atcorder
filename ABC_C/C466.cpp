#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    int ans = 0;
    int i = 1, j = 2;
    while (true) {
        cout << "? " << i << " " << j << endl;

        string result;
        cin >> result;

        if (result == "Yes") {
            ans += (j - i);

            if (j != n) {
                j++;
            }
            else {
                break;
            }
        }
        else {
            if (i + 1 < j) {
                i++;
            }
            else if (j != n) {
                j++;
            }
            else {
                break;
            }
        }
    }

    cout << "! " << ans << endl;
}

// 【改善版】変わる行だけ（右端jをforで回し、左端iはwhileで進める）
// 9〜37行目
//     int i = 1;
//     for (int j = 2; j <= n; j++) {
//         while (i < j) {
//             cout << "? " << i << " " << j << endl;
//
//             string result;
//             cin >> result;
//
//             if (result == "Yes") {
//                 ans += j - i;  // i〜j−1の全部が、jとの距離1以下
//                 break;
//             }
//             i++;
//         }
//     }
//
// 質問の回数：i++は最大N − 1回、Yesはjごとに1回で最大N − 1回 → 合計2N以内
