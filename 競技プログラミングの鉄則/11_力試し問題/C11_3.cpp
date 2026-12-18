#include <bits/stdc++.h>
using namespace std;

int cnt(double middle, vector<int>& a) {
    int chair = 0;
    for (int i = 1; i < (int)a.size(); i++) {
        chair += (int)(a.at(i) / middle);
    }

    return chair;
}


int main() {
    int n, k;
    cin >> n >> k;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a.at(i);
    }

    double left = 0, right = 2000000000, middle = 0;
    for (int i = 1; i <= 100; i++) {
        middle = (left + right) / 2.0;

        if (cnt(middle, a) > k) {
            left = middle;
        }
        else if (cnt(middle, a) < k) {
            right = middle;
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << (int)(a.at(i) / middle);
        if (i != n) {
            cout << " ";
        }
    }
    cout << endl;
}

/*
改善点（変わる行だけ）

// 1. cnt は1回だけ呼んで変数に入れる
// 2. ちょうどKになったら break（それ以上回しても left・right は変わらない）
        int seats = count_seats(mid, a);
        if (seats > k) {
            left = mid;
        }
        else if (seats < k) {
            right = mid;
        }
        else {
            break;
        }

// 3. 名前（好みの範囲）：middle → mid、cnt → count_seats
int count_seats(double mid, vector<int>& a) {
    double left = 0, right = 2000000000, mid = 0;
        cout << (int)(a.at(i) / mid);
*/
