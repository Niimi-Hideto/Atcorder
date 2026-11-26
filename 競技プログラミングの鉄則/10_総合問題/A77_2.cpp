#include <bits/stdc++.h>
using namespace std;

bool check(int len, int n, int k, vector<int>& a) {
    int cnt = 0, now = 0;
    for (int i = 1; i <= n; i++) {
        now += (a.at(i) - a.at(i - 1));
        if (len <= now) {
            cnt++;
            now = 0;
        }

        if (cnt > k) {
            return true;
        }

    }
    if (cnt == k && now + (a.at(n + 1) - a.at(n)) >= len) {
        return true;
    }
    else {
        return false;
    }
}

int main() {
    int n, l, k;
    cin >> n >> l >> k;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a.at(i);
    }
    a.push_back(l);

    int left = 0, right = l;
    int ans = 0;
    while (left <= right) {
        int half = (left + right) / 2;
        if (check(half, n, k, a)) {
            left = half + 1;
            ans = half;
        }
        else {
            right = half - 1;
        }
    }

    cout << ans << endl;
}

/* 改善点（変わる行だけ）

// ① 6行目：a.at(n + 1) = L が入っているので、n + 1 まで回せば最後のピースも8〜11行目と同じ処理で数えられる
    for (int i = 1; i <= n + 1; i++) {
//    13〜15行目（途中で抜ける処理）は消す
//    18〜23行目は「len 以上のピースが k + 1 個以上作れたか」だけになる（② bool は条件式をそのまま return できる）
    return cnt >= k + 1;

// ③ 7行目：外側のかっこはいらない
        now += a.at(i) - a.at(i - 1);

// （好み）39〜42行目、45行目：二分探索の真ん中は mid と書くことが多い
        int mid = (left + right) / 2;
        if (check(mid, n, k, a)) {
            left = mid + 1;
            ans = mid;
            right = mid - 1;
*/
