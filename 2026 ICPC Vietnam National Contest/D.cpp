#define _USE_MATH_DEFINES
#include <bits/stdc++.h>
#include <immintrin.h>

using namespace std;

#define INP "input"
#define OUT "output"

#ifndef M_PI
#define M_PI atan(1) * 4
#endif

/* some template */
template <typename T>
std::ostream& operator<<(std::ostream& out, const std::vector<T>& a) {
    out << (int)a.size() << '\n';
    for (const auto& v : a) out << v << ' ';
    out << endl;
    return out;
}

template <typename T>
std::ostream& operator<<(std::ostream& out, const std::vector<vector<T>>& a) {
    out << (int)a.size() << '\n';
    for (const auto& v : a) {
        for (const auto& value : v) out << value << ' ';
        out << endl;
    }
    return out;
}

template <typename T>
std::istream& operator>>(std::istream& is, std::vector<T>& v) {
    for (auto& x : v) is >> x;
    return is;
}
/* end template */

const long long INF_LL = 1e18;
const int INF = 1e9 + 100;
const long double EPS = 1e-12;
const int BLOCK = 330;
const int dx[4] = {-1, 0, 1, 0};
const int dy[4] = {0, 1, 0, -1};

mt19937 rnd(chrono::system_clock::now().time_since_epoch().count());

const int maxN = 2e5 + 100;
const int MOD = 998244353;

template <typename T>
struct FenwickTree {
    vector<T> fenwick;
    int N;
    FenwickTree() {};
    FenwickTree(int NN) {
        N = NN;
        fenwick = vector<T>(N + 1, 0);
    }

    void update(int x, T val) {
        for (; x <= N; x += x & (-x)) fenwick[x] += val;
    }

    T sum(int x) {
        T res = 0;
        for (; x; x -= x & (-x)) res += fenwick[x];
        return res;
    }

    T get(int L, int R) {
        return sum(R) - sum(L - 1);
    }
};

void sol() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (int i = 0; i < n; i++) sort(adj[i].begin(), adj[i].end());

    vector<int> order, l(n), r(n), parent(n, -1);
    function<void(int, int)> dfs = [&](int u, int pa) {
        l[u] = order.size();
        order.push_back(u);
        parent[u] = pa;
        for (int v : adj[u]) {
            if (v == pa) continue;
            dfs(v, u);
        }
        r[u] = order.size() - 1;
    };
    dfs(0, -1);

    long long ans = 0;
    FenwickTree<int> fw(n);
    for (int u = n - 1; u >= 1; u--) {
        ans += fw.get(l[u] + 1, r[u] + 1);
        fw.update(l[u] + 1, 1);
    }

    for (int u = 0; u < n; u++) {
        int next_idx = r[u] + 1;
        if (next_idx < n) {
            int v = order[next_idx];
            if (parent[v] == u) continue;

            bool ok = true;
            for (int child : adj[u]) {
                if (child == parent[u]) {
                    continue;
                }
                if (v < child) {
                    ok = false;
                    break;
                }
            }
            ans += ok;
        }
    }
    cout << ans << '\n';
}

void solve() {
    clock_t start, end;
    start = clock();
    int T = 1;
    cin >> T;
    int TestCase = 0;
    while (T--) {
        TestCase += 1;
        // cerr << "Processing test = " << TestCase << '\n';
        // cout << "Case #" << TestCase << ": ";
        sol();
        // if (T) cout << '\n';
    }
    end = clock();
    cerr << "Time = " << (double)(end - start) / (double)CLOCKS_PER_SEC << '\n';
}

int main(int argc, char* argv[]) {
    // srand(time(nullptr));
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);
    solve();
    return 0;
}
