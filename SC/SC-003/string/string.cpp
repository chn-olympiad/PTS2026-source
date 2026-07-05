#include <bits/stdc++.h>

using namespace std;

typedef long long lnt;

const int N = 207, M = 3007;

int Tid;

int n, m;
string s;

namespace u1 {
    string ans;
    
    void chk(string const &t) {
        bool fl = false;
        for (size_t i = 0; i + s.size() <= t.size(); ++ i) {
            bool lf = true;
            for (size_t j = 0; j < s.size(); ++ j) {
                if (s[j] != t[i + j]) {
                    lf = false;
                    break;
                }
            }
            if (lf) {
                fl = true;
                break;
            }
        }
        if (!fl) {
            return;
        }
        int k = 0;
        for (size_t i = 0; i < t.size(); ++ i) {
            bool fl = false;
            for (size_t j = 0; i + j < t.size(); ++ j) {
                if (fl) {
                    ++ k;
                    continue;
                }
                if (j >= s.size()) {
                    break;
                }
                if (s[j] < t[i + j]) {
                    break;
                }
                if (s[j] > t[i + j]) {
                    fl = true;
                    ++ k;
                    continue;
                }
                if (j < s.size() - 1) {
                    ++ k;
                }
            }
        }
        if (k == m) {
            ans = t;
        }
    }
    
    void dfs(string &&t) {
        if (t.size() >= ans.size()) {
            return;
        }
        if (s.size() <= t.size()) {
            chk(t);
        }
        dfs(t + '0');
        dfs(t + '1');
    }
    
    void solve() {
        ans = "0123456789123456";
        dfs("");
        if (ans.size() <= 15) {
            cout << ans << '\n';
        } else {
            cout << "Impossible\n";
        }
    }
}

namespace u2 {
    inline int calc(int l) {
        if (l < n) {
            return l * (l + 1) / 2;
        } else {
            return n * (n - 1) / 2 + (n - 1) * (l - n + 1);
        }
    }
    
    int f[M];
    int g[M];
    
    inline bool Min(int &x, int y) {
        if (x > y) {
            x = y;
            return true;
        }
        return false;
    }
    
    void solve() {
        if (m < calc(n)) {
            cout << "Impossible\n";
            return;
        }
        memset(f, 0x3f, sizeof(f));
        for (int i = n; calc(i) <= m; ++ i) {
            f[calc(i)] = i;
            g[calc(i)] = i;
        }
        for (int i = 1; i <= m; ++ i) {
            for (int j = 1; calc(j) < i; ++ j) {
                if (Min(f[i], f[i - calc(j)] + j + 1)) {
                    g[i] = j;
                }
            }
        }
        do {
            for (int i = 0; i < g[m]; ++ i) {
                cout << '0';
            }
            m -= calc(g[m]);
        } while (m && (cout << '1', 1));
        cout << '\n';
    }
}

namespace u3 {
    int chk(int x, int y, int z) {
        int k = 0;
        k += (x + y + z + 1 + y + z) * x / 2;
        k += (n - 1) * (y - n + 1);
        k += (n - 1 + z + 1 + z) * (n - 1) / 2;
        k += (z + 1) * z / 2;
        return k;
    }
    
    void solve() {
        for (int i = n, ie = n + 200; i <= ie; ++ i) {
            for (int y = n; y <= i; ++ y) {
                for (int x = 0; x + y <= i; ++ x) {
                    int z = i - x - y;
                    if (chk(x, y, z) == m) {
                        for (int j = 0; j < x; ++ j) {
                            cout << '0';
                        }
                        for (int j = 0; j < y; ++ j) {
                            cout << '1';
                        }
                        for (int j = 0; j < z; ++ j) {
                            cout << '0';
                        }
                        cout << '\n';
                        return;
                    }
                }
            }
        }
        cout << "Impossible\n";
    }
}

namespace u4 {
    int a, b;
    
    int chk(int x, int y, int z) {
        int k = 0;
        while (x) {
            if (x > a) {
                k += x + y + z;
                -- x;
            } else if (x < a) {
                k += x;
            } else {
                k += n - 1;
            }
            -- x;
        }
        while (z) {
            k += z;
            -- z;
        }
        return k;
    }
    
    void solve() {
        a = 0;
        while (a < n && s[a] == '0') {
            ++ a;
        }
        b = n - a;
        if (!b) {
            u2::solve();
            return;
        }
        for (int i = n, ie = n + 200; i <= ie; ++ i) {
            for (int y = b; y <= i; ++ y) {
                for (int x = a; x + y <= i; ++ x) {
                    int z = i - x - y;
                    if (chk(x, y, z) == m) {
                        for (int j = 0; j < x; ++ j) {
                            cout << '0';
                        }
                        for (int j = 0; j < y; ++ j) {
                            cout << '1';
                        }
                        for (int j = 0; j < z; ++ j) {
                            cout << '0';
                        }
                        cout << '\n';
                        return;
                    }
                }
            }
        }
        cout << "Impossible\n";
    }
}

void INIT() { }

void WORK() {
    cin >> n >> m >> s;
    if (Tid <= 3) {
        u1::solve();
        return;
    }
    if (Tid <= 6) {
        u2::solve();
        return;
    }
    if (Tid <= 9) {
        u3::solve();
        return;
    }
    if (Tid <= 12) {
        u4::solve();
        return;
    }
}

#define filename "string"

int main() {
    #ifdef filename
    freopen(filename ".in", "r", stdin);
    freopen(filename ".out", "w", stdout);
    #endif
    cin.tie(0)->sync_with_stdio(0);
    
    int Turn = 1;
    cin >> Tid;
    cin >> Turn;
    INIT();
    while (Turn -- ) {
        WORK();
    }
    return 0;
}