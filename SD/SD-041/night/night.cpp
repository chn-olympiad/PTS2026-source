#include <bits/stdc++.h>
#ifdef LOCAL
#define debug(...) fprintf(stderr, __VA_ARGS__)
#else
#define debug(...) ((void)0)
#endif

#define FOR(i, a, b) for (ui i = a; i <= (b); ++i)
#define REP(i, a, b) for (ui i = a; i < (b); ++i)
#define RFOR(i, a, b) for (ui i = (a) + 1; i-- > (b); )
#define RREP(i, a, b) for (ui i = a; i > (b); --i)

using namespace std;
using ui = unsigned int;
using i64 = long long;
using u64 = unsigned long long;

// istream &fin = cin;
ifstream fin("night.in");
// ostream &fout = cout;
ofstream fout("night.out");

ui tid;
constexpr ui MAXN = 255;
ui N, M, a[MAXN], b[MAXN];

namespace solution1 {
    deque<ui> d;
    void solve() {
        REP(i, 0, 1u << (N - M)) {
            d.assign(a + 1, a + N + 1);
            REP(j, 0, N - M) {
                if (i >> j & 1) {
                    ui x = d.front();
                    d.pop_front();
                    ui y = d.front();
                    d.pop_front();
                    d.push_back(x ^ y);
                } else {
                    ui x = d.back();
                    d.pop_back();
                    ui y = d.back();
                    d.pop_back();
                    d.push_front(x ^ y);
                }
            }
            bool ok = true;
            REP(i, 0, M) {
                if (d[i] != b[i + 1]) {
                    ok = false;
                }
            }
            if (ok) {
                fout << "Yes\n";
                REP(j, 0, N - M) {
                    fout << 2 - (i >> j & 1) << " \n"[j == N - M - 1];
                }
                return;
            }
        }
        fout << "No\n";
    }
}
namespace solution2 {
    void solve() {
        if (accumulate(a + 1, a + N + 1, 0u, bit_xor<>{}) == b[1]) {
            fout << "Yes\n";
            FOR(i, 2, N) {
                fout << "1" << " \n"[i == N];
            }
        } else {
            fout << "No\n";
        }
    }
}
void test_case() {
    fin >> N >> M;
    FOR(i, 1, N) {
        fin >> a[i];
    }
    FOR(i, 1, M) {
        fin >> b[i];
    }
    if (tid <= 2) {
        solution1::solve();
        return;
    }
    if (tid <= 3) {
        solution2::solve();
        return;
    }
    if ((N - M) % 3 != 0) {
        fout << "No\n";
        return;
    }
    ui cnt = 0;
    while (N > M) {
        a[N - 3] ^= a[N - 2] ^ a[N - 1] ^ a[N];
        N -= 3;
        ++cnt;
    }
    if (equal(a + 1, a + M + 1, b + 1)) {
        fout << "Yes\n";
        REP(i, 0, cnt) {
            fout << "2 2 1 ";
        }
        fout << "\n";
    } else {
        fout << "No\n";
    }
}
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    ui t;
    fin >> tid >> t;
    while (t--) {
        test_case();
    }
}

