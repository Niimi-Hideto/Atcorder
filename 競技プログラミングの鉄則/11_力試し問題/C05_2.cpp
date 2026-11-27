#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> num;
    for (int i = 0; i < 1024; i++) {
        long long tmp = 0;
        for (int j = 9; j >= 0; j--) {
            tmp *= 10;
            if ((i >> j) & 1) {
                tmp += 7;
            }
            else {
                tmp += 4;
            }
        }

        num.push_back(tmp);
    }

    sort(num.begin(), num.end());
    cout << num.at(n - 1) << endl;
}

/* 改善点（変わる行だけ）

// ① 9行目：1024 より「10桁それぞれ2通り＝2^10通り」と意味が見える形にする
    for (int i = 0; i < (1 << 10); i++) {

// ② 13〜18行目：足す数が違うだけなので三項演算子で1行にできる
            tmp += ((i >> j) & 1) ? 7 : 4;

// （気づき）上の桁から「0なら4、1なら7」で作っているので、i の小さい順がそのまま数の小さい順になる
//    なので 24行目の sort はなくても num.at(n - 1) が答え（1024個なのでソートしても問題ない）
*/
