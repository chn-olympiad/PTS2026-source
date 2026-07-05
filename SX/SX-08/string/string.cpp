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
const int N = 205;

int num, n, k;
string s;

namespace Sub1 {
    string ans;
    bool check(const string& t) {
        int m = t.size(), cnt = 0;
        bool flag = false;
        for (int l = 0; l + n - 1 < m; l++) {
            if (t.substr(l, n) == s) {flag = true; break;}
        }
        if (!flag) return false;
        for (int l = 0; l < m; l++) {
            string v;
            for (int r = l; r < m; r++) {
                v += t[r];
                if (v < s) cnt++;
                if (cnt > k) return false;
            }
        } return cnt == k;
    }
    void dfs(string u) {
        if (u.size() > 15) return;
        if (check(u)) {
            if (ans.empty() || u.size() < ans.size()) ans = u;
            return;
        }
        dfs(u + '0'), dfs(u + '1');
    }
    void _main() {
        ans = "", dfs("");
        if (ans == "") ans = "Impossible";
        cout << ans << '\n';
    }
}

void _main() {
    cin >> n >> k >> s;
    return Sub1::_main(), void();
} signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    FILE("string");
    // FLOCAL("string1");

    int t = 1; for (cin >> num >> t; t--; ) _main();
    return 0;
}

// g++ string.cpp -o string -O2 -static -std=gnu++14 -Wall -Wextra -DSPN_LOCAL
// Win@2026SX_Day1#AK!