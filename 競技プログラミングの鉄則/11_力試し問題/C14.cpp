#include <bits/stdc++.h>
using namespace std;

// startから全部の交差点への最短距離を返す
vector<long long> dijkstra(int start, int n, const vector<vector<pair<int, int>>>& g) {
    const long long INF = 1LL << 60;
    vector<long long> dist(n + 1, INF);     // まだ届いていない交差点はINF
    vector<bool> done(n + 1, false);        // 最短距離が確定したか
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;   // {距離, 交差点}を距離の小さい順に取り出す

    dist.at(start) = 0;
    pq.push({ 0, start });
    while (!pq.empty()) {
        auto [d, v] = pq.top();             // いま一番近い交差点を取り出す
        pq.pop();
        if (done.at(v)) {
            continue;                       // もう確定済みなら飛ばす（古い候補）
        }
        done.at(v) = true;                  // vの最短距離が確定

        for (auto [to, cost] : g.at(v)) {   // vから出る道を全部見る
            if (dist.at(v) + cost < dist.at(to)) {
                dist.at(to) = dist.at(v) + cost;   // vを通ったほうが近いなら更新
                pq.push({ dist.at(to), to });
            }
        }
    }
    return dist;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> g(n + 1);   // g.at(a) = {行き先, 長さ}の一覧
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;

        g.at(a).push_back({ b, c });
        g.at(b).push_back({ a, c });           // 双方向なので両方に入れる
    }

    // priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    // vector<pair<int, set<int>>> visited(n + 1, { -1, set<int>() });
    //
    // visited.at(1).first = 0;
    // for (pair<int, int> x : g.at(1)) {
    //     pq.push({ x.second, x.first });
    // }
    //
    // while (!pq.empty()) {
    //     auto [cost, pos] = pq.top();
    //     pq.pop();
    //
    //     if (visited.at(pos).first < cost) {
    //         continue;
    //     }
    //     else if (visited.at(pos).first == cost) {
    //
    //     }
    //
    //     if (visited.at(pos).first != -1) {
    //         visited.at(pos).first = cost;
    //         visited.at(pos).second.insert(pos);
    //     }
    //     else if (visited.at(pos).first > ) {
    //
    //     }
    // }

    vector<long long> dist1 = dijkstra(1, n, g);   // 1からの最短距離
    vector<long long> distN = dijkstra(n, n, g);   // Nからの最短距離（＝Nまでの最短距離）

    int ans = 0;
    for (int v = 1; v <= n; v++) {
        // 1→v→N の最短がちょうど 1→N の最短と同じなら、vは最短経路の上にある
        if (dist1.at(v) + distN.at(v) == dist1.at(n)) {
            ans++;
        }
    }

    cout << ans << endl;
}

// ===== 普通のダイクストラ法（関数にしない形。交差点1から全部の交差点への最短距離を出す） =====
// int main() {
//     int n, m;
//     cin >> n >> m;
//
//     vector<vector<pair<int, int>>> g(n + 1);       // g.at(a) = {行き先, 長さ}の一覧
//     for (int i = 0; i < m; i++) {
//         int a, b, c;
//         cin >> a >> b >> c;
//         g.at(a).push_back({ b, c });
//         g.at(b).push_back({ a, c });               // 双方向なら両方に入れる
//     }
//
//     const long long INF = 1LL << 60;
//     vector<long long> dist(n + 1, INF);            // 今わかっている最短距離（まだ届いていなければINF）
//     vector<bool> done(n + 1, false);               // 最短距離が確定したか
//     priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;   // {距離, 交差点}
//
//     // ① スタートだけ距離0で入れる
//     dist.at(1) = 0;
//     pq.push({ 0, 1 });
//
//     while (!pq.empty()) {
//         // ② いま一番近い交差点を取り出す
//         auto [d, v] = pq.top();
//         pq.pop();
//
//         // ③ もう確定済みなら飛ばす（あとから短い距離で入れ直した、古い候補）
//         if (done.at(v)) {
//             continue;
//         }
//         done.at(v) = true;                         // 取り出した時点でvの最短距離が確定
//
//         // ④ vから出る道を全部見て、vを通ったほうが近くなるなら更新してpush
//         for (auto [to, cost] : g.at(v)) {
//             if (dist.at(v) + cost < dist.at(to)) {
//                 dist.at(to) = dist.at(v) + cost;
//                 pq.push({ dist.at(to), to });
//             }
//         }
//     }
//
//     // ⑤ dist.at(i) が交差点1からiへの最短距離（届かなければINFのまま）
//     for (int i = 1; i <= n; i++) {
//         if (dist.at(i) == INF) {
//             cout << -1 << endl;
//         }
//         else {
//             cout << dist.at(i) << endl;
//         }
//     }
// }
