#include <bits/stdc++.h>
using namespace std;

struct Node {
    int l = -1, r = -1;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<Node> tr(n + 1);
    vector<int> indeg(n + 1);
    for (int i = 1; i <= n; ++i) {
        int a, b; cin >> a >> b;
        tr[i].l = a;
        tr[i].r = b;
        if (a != -1) indeg[a]++;
        if (b != -1) indeg[b]++;
    }
    // Find root (node with indeg 0)
    int root = 1;
    for (int i = 1; i <= n; ++i) if (indeg[i] == 0) { root = i; break; }

    // BFS to compute depth
    vector<int> depth(n + 1, 0);
    queue<int> q;
    depth[root] = 1;
    q.push(root);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == -1) continue;
        int l = tr[u].l, r = tr[u].r;
        if (l != -1) { depth[l] = depth[u] + 1; q.push(l); }
        if (r != -1) { depth[r] = depth[u] + 1; q.push(r); }
    }

    int t; cin >> t;
    auto inorder = [&](auto&& self, int u, vector<int>& out) -> void {
        if (u == -1) return;
        self(self, tr[u].l, out);
        out.push_back(u);
        self(self, tr[u].r, out);
    };

    while (t--) {
        int k; cin >> k;
        // swap all nodes whose depth is multiple of k
        for (int i = 1; i <= n; ++i) {
            if (depth[i] > 0 && depth[i] % k == 0) swap(tr[i].l, tr[i].r);
        }
        vector<int> res; res.reserve(n);
        inorder(inorder, root, res);
        for (size_t i = 0; i < res.size(); ++i) {
            if (i) cout << ' ';
            cout << res[i];
        }
        cout << "\n";
    }
    return 0;
}

