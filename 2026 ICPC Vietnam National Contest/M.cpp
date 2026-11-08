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

struct Node {
    long long sum, suffix;
    Node(int x) {
        sum = x;
        suffix = x;
    }
    Node(long long s, long long suf) {
        sum = s;
        suffix = suf;
    }
    Node() {};
};

Node merge(Node l, Node r) {
    Node root;
    root.sum = l.sum + r.sum;
    root.suffix = max(r.suffix, l.suffix + r.sum);
    return root;
}
class SegmentTree {
   private:
    vector<Node> IT;
    int n;

    void update(int i, int L, int R, int u, int val) {
        if (L > u || R < u) return;
        if (L == R) {
            IT[i] = Node(val);
            return;
        }
        int mid = (L + R) >> 1;
        update(i << 1, L, mid, u, val);
        update(i << 1 | 1, mid + 1, R, u, val);
        IT[i] = merge(IT[i << 1], IT[i << 1 | 1]);
    }

    Node get(int i, int L, int R, int u, int v) {
        if (L > v || R < u) return Node(0, -INF_LL);
        if (L >= u && R <= v) return IT[i];
        int mid = (L + R) >> 1;
        Node left = get(i << 1, L, mid, u, v);
        Node right = get(i << 1 | 1, mid + 1, R, u, v);
        return merge(left, right);
    }

   public:
    SegmentTree(int _n = 1) {
        IT = vector<Node>(_n * 4, Node(0, -INF_LL));
        n = _n;
    }
    void update(int u, int val) {
        update(1, 0, n - 1, u, val);
    }

    Node get(int L, int R) {
        return get(1, 0, n - 1, L, R);
    }
};

void sol() {
    int n;
    cin >> n;
    vector<int> last(n, -1);
    vector<int> c(n);
    cin >> c;
    long long ans = -INF_LL;
    SegmentTree st(n);
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        c[i]--;
        if (last[c[i]] != -1) {
            st.update(last[c[i]], 0);
        }
        last[c[i]] = i;
        st.update(i, a);
        ans = max(ans, st.get(0, i).suffix);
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
