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

void sol() {
    string s;
    cin >> s;
    int n = s.size();
    vector<int> d(n + 1, 0);
    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && s[i] == s[j]) j++;
        d[j - i]++;
        i = j;
    }
    int k = n;
    while (!d[k]) k--;
    if (k > 1) {
        if (k == 2) {
            d[1] += 2;
            d[2] -= 1;
        } else {
            int x = (k - 1) / 2;
            int y = k - x - 1;
            d[1]++;
            d[x]++;
            d[y]++;
            d[k]--;
        }
    }
    int sum = 0, c = 0;
    vector<int> ans(n, 0);
    for (int i = n; i >= 1; i--) {
        c += d[i];
        sum += d[i] * i;
        ans[i - 1] = sum - c * (i - 1);
    }
    for (int i = 0; i < n; i++) cout << ans[i] << ' ';
    cout << '\n';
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
