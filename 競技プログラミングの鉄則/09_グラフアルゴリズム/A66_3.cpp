#include <bits/stdc++.h>
using namespace std;

struct UnionFind {
    vector<int> size;
    vector<int> root;

    void init(int n) {
        size.assign(n + 1, 1);
        root.assign(n + 1, -1);
    }

    bool same(int u, int v) {
        int ur, vr;
        for (int i = u; ; i = root.at(i)) {
            if (root.at(i) == -1) {
                ur = i;
                break;
            }
        }
        for (int i = v; ;i = root.at(i)) {
            if (root.at(i) == -1) {
                vr = i;
                break;
            }
        }

        return ur == vr;
    }

    void unite(int u, int v) {
        if (same(u, v)) return;

        int ur, vr;
        for (int i = u; ; i = root.at(i)) {
            if (root.at(i) == -1) {
                ur = i;
                break;
            }
        }
        for (int i = v; ; i = root.at(i)) {
            if (root.at(i) == -1) {
                vr = i;
                break;
            }
        }

        if (size.at(ur) >= size.at(vr)) {
            size.at(ur) += size.at(vr);
            root.at(vr) = ur;
        }
        else {
            size.at(vr) += size.at(ur);
            root.at(ur) = vr;
        }
    }
};

int main() {
    int n, q;
    cin >> n >> q;

    UnionFind uf;
    uf.init(n);

    for (int i = 0; i < q; i++) {
        int type, u, v;
        cin >> type >> u >> v;

        if (type == 1) {
            uf.unite(u, v);
        }
        else {
            cout << (uf.same(u, v) ? "Yes" : "No") << endl;
        }
    }
}

/* 改善点（変わる行だけ）

// ② 6行目：入っているのは「根」ではなく「1つ上の親」なので par にする（10・50・54行目の root も par に）
    vector<int> par;

// ① 15〜26行目・35〜46行目：根を探すループが4回出てくるので、根を返す関数を1つ作る
    int root(int x) {
        while (par.at(x) != -1) {
            x = par.at(x);
        }
        return x;
    }
//    same は1行になる（14〜28行目）
    bool same(int u, int v) {
        return root(u) == root(v);
    }

// ③ 32〜46行目：same の中と 35〜46行目で根を2回探しているので、先に根を出してから比べる
        int ur = root(u), vr = root(v);
        if (ur == vr) return;
*/
