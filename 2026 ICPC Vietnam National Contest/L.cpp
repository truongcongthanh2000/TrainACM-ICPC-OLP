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

struct State {
    int score, penalty, count;
    State() {};
    State(int s, int p, int c) {
        score = s;
        penalty = p;
        count = c;
    }
};

void sol() {
    int n, m;
    cin >> n >> m;
    int maxP = m * 20000;
    vector<vector<State>> teams(n);
    vector<int> q(n);
    for (int i = 0; i < n; i++) {
        int base = 0, baseP = 0;
        vector<int> question;
        for (int j = 0; j < m; j++) {
            char c;
            cin >> c;
            if (c == '-') {
                continue;
            }
            int p;
            cin >> p;
            if (c == '+') {
                base++;
                baseP += p;
                continue;
            }
            question.push_back(p);
        }
        vector<pair<int, int>> states;
        q[i] = question.size();
        for (int mask = 0; mask < (1 << q[i]); mask++) {
            int cur = base;
            int cur_p = baseP;
            for (int u = 0; u < q[i]; u++) {
                int bit = (mask >> u) & 1;
                if (bit) {
                    cur++;
                    cur_p += question[u];
                }
            }
            states.push_back({cur, cur_p});
        }
        sort(states.begin(), states.end(), [&](const auto& a, const auto& b) {
            if (a.first != b.first) {
                return a.first < b.first;
            }
            return a.second > b.second;
        });
        for (int u = 0; u < states.size();) {
            int v = u;
            while (v < states.size() && states[u] == states[v]) v++;
            teams[i].push_back({State(states[u].first, states[u].second, v - u)});
            u = v;
        }
    }
    /*
        P(score, penalty) = nWays(score, penalty) / 2^(q_i)
        Equal every denom = 2^m -> nWays(score, penalty) * 2^(m - q_i)

        E(i) = 1 + sum{j != i} P(j better i)
             = 1 + (1 / 2^q_i) * sum_{A: (score, penalty) in teams[i]} ( nWays(A) * P(other (score, penalty) > A) )
             = 1 + (1 / 2^(q_i + m)) * sum_{A in teams[i]} ( count(A) * better_weight(A) )
    */

    vector<vector<long long>> prefix_sum(m + 1, vector<long long>(maxP + 1, 0));
    vector<long long> total_sum(m + 1, 0);
    for (int i = 0; i < n; i++) {
        for (auto it : teams[i]) {
            int w = it.count * (1 << (m - q[i]));
            prefix_sum[it.score][it.penalty] += w;
            total_sum[it.score] += w;
        }
    }
    for (int score = 0; score <= m; score++) {
        for (int p = 1; p <= maxP; p++) {
            prefix_sum[score][p] += prefix_sum[score][p - 1];
        }
    }

    vector<vector<long long>> before(m + 1, vector<long long>(maxP + 1, 0));

    for (int i = 0; i < n; i++) {
        int scale = (1 << (m - q[i]));
        vector<long long> suffix_sum(teams[i].size() + 1, 0);
        for (int idx = teams[i].size() - 1; idx >= 0; idx--) {
            suffix_sum[idx] = suffix_sum[idx + 1] + teams[i][idx].count * scale;
        }

        long long num = 0;
        for (int idx = 0; idx < teams[i].size(); idx++) {
            int score = teams[i][idx].score;
            int penalty = teams[i][idx].penalty;

            long long better_w = 0;
            for (int j = score + 1; j <= m; j++) better_w += total_sum[j];

            if (penalty > 0) {
                better_w += prefix_sum[score][penalty - 1];
            }

            better_w -= suffix_sum[idx + 1];
            better_w += before[score][penalty];
            before[score][penalty] += teams[i][idx].count * scale;

            num += teams[i][idx].count * better_w;
        }

        long long dem = 1 << (q[i] + m);
        num = dem + num;
        long long g = __gcd(dem, num);
        dem /= g;
        num /= g;

        cout << num << "/" << dem << '\n';
    }
}

void solve() {
    clock_t start, end;
    start = clock();
    int T = 1;
    // cin >> T;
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
