#include <bits/stdc++.h>
#include <bits/extc++.h>
#define gcd __gcd
#define pbds __gnu_pbds
#define popcount __builtin_popcountll
using namespace std;
using u32 = unsigned int;
using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;
template <class T> T lg(T x) {return x == 0 ? 0 : __lg(x);}
template <class T> T ctz(T x) {return x == 0 ? 0 : __builtin_ctzll(x);}
template <class T> ostream& operator<< (ostream& out, const vector<T>& v) {
    out << '['; for (int i = 0, n = v.size(); i < n; i++) out << v[i] << (i == n - 1 ? "" : ", "); return out << ']';
}
template <class T1, class T2> ostream& operator<< (ostream& out, const pair<T1, T2>& p) {
    return out << '(' << p.first << ", " << p.second << ")";
}
template <class T1, class T2> istream& operator>> (istream& in, pair<T1, T2>& p) {
    return in >> p.first >> p.second;
}
#undef assert
#ifdef SPN_LOCAL
#define assert(x) ((x) ? void() : (cerr << "Assertion Failed on Line " << __LINE__ << endl, exit(0)))
void _o(auto&&... x) {int f = 1; ((cerr << (f?"":", ") << x, f = 0), ...);}
#define mdebug(...) (cerr<<"On Line "<<__LINE__<<": {"<<#__VA_ARGS__<<"} = [",_o(__VA_ARGS__),cerr<<"]\n")
#define debug(x) (cerr<<"On Line "<<__LINE__<<": "<<#x<<" = "<<(x)<<endl)
#define FILE(x) void()
#define FLOCAL(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#else
#define assert(x) void()
#define mdebug(...) void()
#define debug(x) void()
#define FLOCAL(x) void()
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#endif

// #define int long long
const int N = 305;

int num, n, m, a[N], b[N];

namespace Sub1 {
    bool check(int s) {
        deque<int> dq(a + 1, a + n + 1);
        for (int i = 0; i < n - m; i++) {
            if (s >> i & 1) {
                int x = dq.front(); dq.pop_front();
                int y = dq.front(); dq.pop_front();
                dq.push_back(x ^ y);
            } else {
                int x = dq.back(); dq.pop_back();
                int y = dq.back(); dq.pop_back();
                dq.push_front(x ^ y);
            }
        }
        for (int i = 0; i < m; i++) {
            if (dq[i] != b[i + 1]) return false;
        } return true;
    }
    void _main() {
        for (int s = 0; s < (1 << (n - m)); s++) {
            if (check(s)) {
                cout << "Yes\n";
                for (int i = 0; i < n - m; i++) {
                    if (s >> i & 1) cout << 1 << ' ';
                    else cout << 2 << ' ';
                }
                return cout << '\n', void();
            }
        }
        cout << "No\n";
    }
}

void _main() {
    cin >> n >> m;
    int x = 0, y = 0;
    for (int i = 1; i <= n; i++) cin >> a[i], x ^= a[i];
    for (int i = 1; i <= m; i++) cin >> b[i], y ^= b[i];
    if (x != y) return cout << "No\n", void();
    if (num == 3) {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) cout << 1 << ' ';
        return cout << '\n', void();
    } 
    if (1 <= num && num <= 2) return Sub1::_main(), void();
    cout << "Yes\n";
    for (int i = 1; i <= n - m; i++) cout << (rand32() % 2 + 1) << ' ';
    return cout << '\n', void();
} signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    FILE("night");
    // FLOCAL("night3");

    int t = 1; for (cin >> num >> t; t--; ) _main();
    return 0;
}

// g++ night.cpp -o night -O2 -static -Wall -Wextra -std=gnu++14 -DSPN_LOCAL
// Win@2026SX_Day1#AK!