#include <bits/stdc++.h>
#define ll long long
using namespace std;
inline ll Read() {
    int sig = 1; ll x = 0; char c = getchar();
    while(!isdigit(c)) { if(c == '-') sig = -1; c = getchar(); }
    while(isdigit(c)) x = (x << 3) + (x << 1) + (c ^ '0'), c = getchar();
    return x * sig;
}
void Write(ll x) {
    if(x < 0) putchar('-'), x = -x;
    if(x > 9) Write(x / 10);
    putchar(x % 10 + 48);
}
bool ST;
const int N = 205, K = 3005;
int n, k, a[N], b[N], fail[N], cnt[N], nxt[2][N], addlst[N];
bool Comp(int l, int r) {
    int i;
    for(i = l; i <= min(r, l + n - 1); i++) if(b[i] != a[i - l + 1]) return b[i] < a[i - l + 1];
    return false;
}
int Calc(int len) {
    int i = len - 1, cnt = Comp(len, len);
    while(i) {
        if(Comp(len - i, len)) cnt++;
        i = fail[i];
    }
    return cnt;
}
void Init() {
    int i, j; fail[1] = 0, cnt[1] = 1;
    for(i = 2, j = 0; i <= n; i++) {
        while(j && a[j + 1] != a[i]) j = fail[j];
        if(a[j + 1] == a[i]) j++;
        fail[i] = j, cnt[i] = cnt[j] + 1;
    }
    nxt[a[1]][0] = 1, nxt[a[1] ^ 1][0] = 0;
    b[1] = 0, addlst[0] = Calc(1);
    for(i = 1; i <= n; i++) {
        b[i] = a[i];
        nxt[0][i] = (i < n && !a[i + 1]) ? i + 1 : nxt[0][fail[i]];
        b[i + 1] = 0, addlst[i] = Calc(i + 1);
        nxt[1][i] = (i < n && a[i + 1]) ? i + 1 : nxt[1][fail[i]];
    }
    // for(i = 0; i <= n; i++) cerr << fail[i] << ' ' << addlst[i] << endl;
    // cerr << endl;
}
namespace Sub1 {
    const int N = 55, K = 505, inf = 1e9;
    int f[2][N][K][K];
    bool vis[2][N][K][K], lst[2][N][K][K];
    struct Status {
        int match, suf, cnt;
        bool full;
        Status() : match(0), suf(0), cnt(0), full(false) {}
        Status(int _match, int _suf, int _cnt, bool _full) : 
            match(_match), suf(_suf), cnt(_cnt), full(_full) {}
    }st[2][N][K][K];
    void DP() {
        int i, j, x, y; queue<Status> q;
        for(i = 0; i < 2; i++) for(j = 0; j <= n; j++) for(x = 0; x <= k; x++) for(y = 0; y <= k; y++) {
            vis[i][j][x][y] = false, f[i][j][x][y] = inf;
        }
        vis[0][0][0][0] = true, f[0][0][0][0] = 0, q.emplace(0, 0, 0, 0);
        while(!q.empty()) {
            Status t = q.front(), _t; q.pop();
            // cerr << "f " << t.full << ' ' << t.cnt << ' ' << t.suf << ' ' << t.match << ' ';
            // cerr << f[t.full][t.match][t.suf][t.cnt] << endl;
            if(t.full && t.cnt == k) {
                vector<bool> vec;
                while(t.full || t.cnt || t.suf || t.match) {
                    vec.emplace_back(lst[t.full][t.match][t.suf][t.cnt]);
                    t = st[t.full][t.match][t.suf][t.cnt];
                }
                reverse(vec.begin(), vec.end());
                for(auto v : vec) putchar(v + 48);
                putchar('\n'); return ;
            }
            _t.match = nxt[0][t.match], _t.suf = t.suf + addlst[t.match];
            _t.cnt = t.cnt + _t.suf + cnt[_t.match], _t.full = t.full;
            if(_t.match == n) _t.cnt--, _t.full = true;
                // cerr << " -> " << _t.full << ' ' << _t.cnt << ' ' << _t.suf << ' ' << _t.match << endl;
            if(_t.cnt <= k && !vis[_t.full][_t.match][_t.suf][_t.cnt]) {
                q.emplace(_t), vis[_t.full][_t.match][_t.suf][_t.cnt] = true;
                st[_t.full][_t.match][_t.suf][_t.cnt] = t, lst[_t.full][_t.match][_t.suf][_t.cnt] = false;
                f[_t.full][_t.match][_t.suf][_t.cnt] = f[t.full][t.match][t.suf][t.cnt] + 1;
            }
            _t.match = nxt[1][t.match], _t.suf = t.suf;
            _t.cnt = t.cnt + _t.suf + cnt[_t.match], _t.full = t.full;
            if(_t.match == n) _t.cnt--, _t.full = true;
                // cerr << " -> " << _t.full << ' ' << _t.cnt << ' ' << _t.suf << ' ' << _t.match << endl;
            if(_t.cnt <= k && !vis[_t.full][_t.match][_t.suf][_t.cnt]) {
                q.emplace(_t), vis[_t.full][_t.match][_t.suf][_t.cnt] = true;
                st[_t.full][_t.match][_t.suf][_t.cnt] = t, lst[_t.full][_t.match][_t.suf][_t.cnt] = true;
                f[_t.full][_t.match][_t.suf][_t.cnt] = f[t.full][t.match][t.suf][t.cnt] + 1;
            }
        }
        printf("Impossible\n");
    }
}
namespace Sub2 {
    const int N = 55, B = 205, K = 2005, inf = 1e9;
    int f[2][N][B][K];
    bool vis[2][N][B][K], lst[2][N][B][K];
    struct Status {
        int match, suf, cnt;
        bool full;
        Status() : match(0), suf(0), cnt(0), full(false) {}
        Status(int _match, int _suf, int _cnt, bool _full) : 
            match(_match), suf(_suf), cnt(_cnt), full(_full) {}
    }st[2][N][205][K];
    void DP() {
        int i, j, x, y; queue<Status> q;
        for(i = 0; i < 2; i++) for(j = 0; j <= n; j++) for(x = 0; x < B; x++) for(y = 0; y <= k; y++) {
            vis[i][j][x][y] = false, f[i][j][x][y] = inf;
        }
        vis[0][0][0][0] = true, f[0][0][0][0] = 0, q.emplace(0, 0, 0, 0);
        while(!q.empty()) {
            Status t = q.front(), _t; q.pop();
            // cerr << "f " << t.full << ' ' << t.cnt << ' ' << t.suf << ' ' << t.match << ' ';
            // cerr << f[t.full][t.match][t.suf][t.cnt] << endl;
            if(t.full && t.cnt == k) {
                vector<bool> vec;
                while(t.full || t.cnt || t.suf || t.match) {
                    vec.emplace_back(lst[t.full][t.match][t.suf][t.cnt]);
                    t = st[t.full][t.match][t.suf][t.cnt];
                }
                reverse(vec.begin(), vec.end());
                for(auto v : vec) putchar(v + 48);
                putchar('\n'); return ;
            }
            _t.match = nxt[0][t.match], _t.suf = t.suf + addlst[t.match];
            _t.cnt = t.cnt + _t.suf + cnt[_t.match], _t.full = t.full;
            if(_t.match == n) _t.cnt--, _t.full = true;
                // cerr << " -> " << _t.full << ' ' << _t.cnt << ' ' << _t.suf << ' ' << _t.match << endl;
            if(_t.cnt <= k && !vis[_t.full][_t.match][_t.suf][_t.cnt]) {
                q.emplace(_t), vis[_t.full][_t.match][_t.suf][_t.cnt] = true;
                st[_t.full][_t.match][_t.suf][_t.cnt] = t, lst[_t.full][_t.match][_t.suf][_t.cnt] = false;
                f[_t.full][_t.match][_t.suf][_t.cnt] = f[t.full][t.match][t.suf][t.cnt] + 1;
            }
            _t.match = nxt[1][t.match], _t.suf = t.suf;
            _t.cnt = t.cnt + _t.suf + cnt[_t.match], _t.full = t.full;
            if(_t.match == n) _t.cnt--, _t.full = true;
                // cerr << " -> " << _t.full << ' ' << _t.cnt << ' ' << _t.suf << ' ' << _t.match << endl;
            if(_t.cnt <= k && !vis[_t.full][_t.match][_t.suf][_t.cnt]) {
                q.emplace(_t), vis[_t.full][_t.match][_t.suf][_t.cnt] = true;
                st[_t.full][_t.match][_t.suf][_t.cnt] = t, lst[_t.full][_t.match][_t.suf][_t.cnt] = true;
                f[_t.full][_t.match][_t.suf][_t.cnt] = f[t.full][t.match][t.suf][t.cnt] + 1;
            }
        }
        printf("Impossible\n");
    }
}
namespace Sub3 {
    const int N = 55, K = 2005, inf = 1e9;
    int f[2][K], lst[2][K], lsto[2][K];
    void DP() {
        int i, j, o;
        for(i = 0; i < 2; i++) for(j = 0; j <= k; j++) f[i][j] = inf;
        f[0][0] = 0;
        for(i = 0; i < k; i++) for(o = 0; o < 2; o++) {
            for(j = 1; j <= k; j++) {
                int t = j < n ? (j * (j + 1) / 2) : (n * (n - 1) / 2 + (j - n + 1) * (n - 1));
                if(i + t <= k) {
                    int &_f = f[o | (j >= n)][i + t];
                    if(_f > f[o][i] + j + 1) {
                        _f = min(_f, f[o][i] + j + 1), lst[o | (j >= n)][i + t] = j;
                        lsto[o | (j >= n)][i + t] = o;
                    }
                }
            }
        }
        if(f[1][k] < inf) {
            o = 1, i = k;
            vector<int> vec;
            while(i) {
                int T = lst[o][i];
                while(T--) vec.emplace_back(0);
                vec.emplace_back(1);
                int _o = lsto[o][i], j = lst[o][i];
                int t = j < n ? (j * (j + 1) / 2) : (n * (n - 1) / 2 + (j - n + 1) * (n - 1));
                o = _o, i -= t;
            }
            vec.pop_back();
            for(auto v : vec) putchar(v + 48);
            putchar('\n'); return ;
        }
        else printf("Impossible\n");
    }
}
int C;
void Solve() {
    int i; n = Read(), k = Read();
    char c = getchar();
    while(!isdigit(c)) c = getchar();
    bool b0 = true;
    for(i = 1; i <= n; i++) a[i] = c ^ '0', b0 &= !a[i], c = getchar();
    Init();
    if(b0) Sub3::DP();
    else if((C >= 7 && C <= 12) || C > 15) Sub2::DP();
    else Sub1::DP();
}
bool ED;
int main() {
    freopen("string.in", "r", stdin), freopen("string.out", "w", stdout);
    C = Read();
    int T = Read();
    while(T--) Solve();
}