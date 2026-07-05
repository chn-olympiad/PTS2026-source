#include <bits/stdc++.h>
#define ull unsigned long long
#define pii pair<int, int>
using namespace std;
const int N = 205, K = 2001, mod1 = 1011451423, mod2 = 1e9 + 9, P = 20090723, M = 8e4 + 5;
int _, T, n, k, idx, val[M], nxt[M][2];
string S[M];
char str[N];
vector<bitset<K> > f, g, ok[50], dp[50], ori;
inline pii operator + (pii x, pii y) {
    x.first += y.first, x.second += y.second;
    if(x.first >= mod1) x.first -= mod1;
    if(x.second >= mod2) x.second -= mod2;
    return x;
}
inline pii operator + (pii x, int y) {
    x.first += y, x.second += y;
    if(x.first >= mod1) x.first -= mod1;
    if(x.second >= mod2) x.second -= mod2;
    return x;
}
inline pii operator * (pii x, pii y) {
    x.first = 1ll * x.first * y.first % mod1, x.second = 1ll * x.second * y.second % mod2;
    return x;
}
inline pii operator * (pii x, int y) {
    x.first = 1ll * x.first * y % mod1, x.second = 1ll * x.second * y % mod2;
    return x;
}
struct Node {
    ull key; int val;
};
struct Unordered_Map {
    int fir[P], nxt[M], del[M], tl, idx; Node val[M];
    inline int& operator [] (ull key) {
        int u = key % P;
        for(int i = fir[u]; i; i = nxt[i]) if(val[i].key == key) {
            return val[i].val;
        }
        if(!fir[u]) del[++tl] = u;
        idx++, nxt[idx] = fir[u], fir[u] = idx, val[idx].key = key, val[idx].val = 0;
        return val[idx].val;
    }
    inline bool find (ull key) {
        int u = key % P;
        for(int i = fir[u]; i; i = nxt[i]) if(val[i].key == key) {
            return true;
        }
        return false;
    }
    inline void clear() {
        for(int i = 1; i <= tl; i++) fir[del[i]] = 0;
        idx = tl = 0;
    }
}mp;
inline void solve() {
    // cerr << "==========new==========\n";
    scanf("%d%d%s", &n, &k, str + 1);
    auto gethsh = [&](pii x) {
        return 1ull * x.first * mod2 + x.second;
    };
    mp[0] = idx++, S[0] = "";
    if(n == 1) {
        if(str[1] == '1') {
            mp[gethsh(make_pair(48, 48))] = idx++, S[1] = "0";        
        }
        else if(str[1] == '0') {
            mp[gethsh(make_pair(49, 49))] = idx++, S[2] = "1";       
        }
        else assert(false);
    }
    else {
        mp[gethsh(make_pair(48, 48))] = idx++, S[1] = "0";
        mp[gethsh(make_pair(49, 49))] = idx++, S[2] = "1";
    }
    pii hsh = make_pair(0, 0);
    for(int i = 1; i <= n; i++) hsh = hsh * 131 + (int)(str[i]);
    mp[gethsh(hsh)] = -1;
    // cerr << "begin " << idx << '\n';
    for(int i = n; i; i--) {
        pii hsh = make_pair(0, 0);
        string now = "";
        // cerr << "Test " << i << ' ' << idx << '\n';
        for(int j = i; j <= n; j++) {
            if(i == 1 && j == n) continue ;
            hsh = hsh * 131 + ((int)str[j]);
            now.push_back(str[j]);
            // cerr << "Debug " << i << ' ' << j << ' ' << now << ' ' << idx << '\n';
            if(str[j + 1] == '0') {
                // cerr << i << ' ' << j << '\n';
                pii nw = hsh * 131 + 49;
                if(!mp.find(gethsh(nw))) {
                    now.push_back('1');
                    S[idx] = now, mp[gethsh(nw)] = idx++;
                    now.pop_back();
                }
                nw = hsh * 131 + 48;
                if(!mp.find(gethsh(nw))) {
                    now.push_back('0');
                    // cerr << "upd " << now << '\n';
                    S[idx] = now, mp[gethsh(nw)] = idx++;
                    now.pop_back();
                }
            }
            else {
                pii nw = hsh * 131 + 48;
                if(!mp.find(gethsh(nw))) {
                    now.push_back('0');
                    S[idx] = now, mp[gethsh(nw)] = idx++;
                    now.pop_back();
                }
                nw = hsh * 131 + 49;
                if(!mp.find(gethsh(nw))) {
                    now.push_back('1');
                    S[idx] = now, mp[gethsh(nw)] = idx++;
                    now.pop_back();
                }
            }
            // cerr << i << ' ' << j << ' ' << idx << '\n';
        }
    }
    hsh = make_pair(0, 0);
    for(int i = 1; i <= n; i++) hsh = hsh * 131 + (int)(str[i]), S[idx].push_back(str[i]);
    mp[gethsh(hsh)] = idx++;
    // for(int i = 0; i < idx; i++) cerr << i << ' ' << S[i] << '\n';
    // exit(0);
    int up = idx * 2 - 1;
    for(int i = 0; i < idx; i++) {
        array<int, 2> lst = {0, 0};
        pii hsh0 = make_pair(48, 48), hsh1 = make_pair(49, 49);
        if(mp.find(gethsh(hsh0))) lst[0] = mp[gethsh(hsh0)];
        if(mp.find(gethsh(hsh1))) lst[1] = mp[gethsh(hsh1)];
        int siz = S[i].size();
        for(int j = 0; j < siz; j++) {
            hsh0 = hsh0 * 131 + ((int)S[i][j]);
            hsh1 = hsh1 * 131 + ((int)S[i][j]);
            if(mp.find(gethsh(hsh0))) lst[0] = mp[gethsh(hsh0)];
            if(mp.find(gethsh(hsh1))) lst[1] = mp[gethsh(hsh1)];
        }
        if(i == idx - 1) {
            if(lst[0] < idx - 1) lst[0] += idx;
            if(lst[1] < idx - 1) lst[1] += idx;
            nxt[i][0] = lst[0], nxt[i][1] = lst[1];
        }
        else {
            nxt[i][0] = lst[0], nxt[i][1] = lst[1];
            if(lst[0] < idx - 1) lst[0] += idx;
            if(lst[1] < idx - 1) lst[1] += idx;
            nxt[i + idx][0] = lst[0], nxt[i + idx][1] = lst[1];
        }
        // cerr << "nxt " << i << ' ' << nxt[i][0] << ' ' << nxt[i][1] << '\n';
    }
    // for(int i = 0; i < up; i++) {
    //     cerr << "nxt " << i << ' ' << nxt[i][0] << ' ' << nxt[i][1] << '\n';
    // }
    // exit(0);
    for(int i = 0; i < idx; i++) {
        int siz = S[i].size();
        // cerr << "i = " << i << '\n';
        for(int j = 0, k = 1; j < siz; j++, k++) {
            // cerr << j << ' ' << k << ' ' << val[i] << '\n';
            if(S[i][j] == str[k]) {
                // cerr << "test " << k << '\n';
                if(k < n) val[i]++;
                else break ;
            }
            else if(S[i][j] < str[k]) {
                val[i] = -1; break ;
            }
            else if(S[i][j] > str[k]) {
                break ;
            }
            else assert(false);
        }
        if(i < idx - 1) val[i + idx] = val[i];
        // cerr << "val " << i << ' ' << val[i] << '\n';
    }
    // for(int i = 0; i < up; i++) {
    //     cerr << "val " << i << ' ' << val[i] << '\n';
    // }
    // exit(0);
    bitset<K> bs; bs.reset();
    f = g = ori = vector<bitset<K> > (up, bs); g[0][0] = 1, ok[0] = g;
    int B = 50;
    int ans = 0; bool fl = false;
    int cx = -1, cy = -1;
    while(!fl && ans < 2499) {
        ans++;
        for(int i = 0; i < up; i++) if(g[i]._Find_first() <= k) {
            fl = true;
            for(int o : {0, 1}) {
                int nw = nxt[i][o], vv;
                vv = val[nw] == -1 ? ans : val[nw];
                // cerr << "nxt " << i << ' ' << o << ' ' << nw << ' ' << vv << '\n';
                if(vv == 0 && nw == i) continue ;
                f[nw] |= g[i] << vv;
            }
        }
        if(!fl) {
            puts("Impossible"); return ;
        }
        g = f, f = ori;
        if(ans % B == 0) ok[ans / B] = g;
        fl = false;
        for(int i = idx - 1; i < up; i++) {
            if(g[i][k]) {
                cx = i, cy = k, fl = true; break ;
            }
        }
        // for(int i = 0; i < up; i++) {
        //     printf("dp[%d][%d] = ", ans, i);
        //     for(int j = 0; j <= k; j++) if(g[i][j]) printf("%d ", j);puts("");
        // }
        // cerr << "ok " << ans << '\n';
    }
    if(cx == -1) {
        puts("Impossible"); return ;
    }
    // cerr << cx << ' ' << cy << '\n';
    string Ans(ans, '?');
    for(int i = ans / B; ~i; i--) {
        int L = i * B, R = min(ans, (i + 1) * B) - 1;
        // cerr << i << ' ' << L << ' ' << R << '\n';
        dp[0] = ok[i];
        for(int j = L; j < R; j++) {
            dp[j + 1 - L] = ori;
            for(int i = 0; i < up; i++) if(dp[j - L][i]._Find_first() <= k) {
                for(int o : {0, 1}) {
                    int nw = nxt[i][o], vv;
                    vv = val[nw] == -1 ? (j + 1) : val[nw];
                    // cerr << j << ' ' << i << ' ' << o << ' ' << nw << ' ' << vv << '\n';
                    dp[j + 1 - L][nw] |= dp[j - L][i] << vv;
                }
            }
        }
        for(int j = R; j >= L; j--) {
            fl = false;
            // for(int i = 0; i < up; i++) {
            //     printf("Dp[%d][%d] = ", j, i);
            //     for(int o = 0; o <= k; o++) if(dp[j - L][i][o]) printf("%d ", o);puts("");
            // }
            // cerr << "print " << j << '\n';
            for(int i = 0; i < up && !fl; i++) {
                for(int o : {0, 1}) {
                    int nw = nxt[i][o], vv;
                    vv = val[nw] == -1 ? (j + 1) : val[nw];
                    if(nw == cx && vv <= cy && dp[j - L][i][cy - vv]) {
                        Ans[j] = o + 48;
                        cx = i, cy -= vv;
                        fl = true; break ;
                    }
                }
            }
            if(!fl) assert(false);
        }
    }
    assert(cx == 0 && cy == 0);
    reverse(Ans.begin(), Ans.end());
    for(int i = 0; i < ans; i++) putchar(Ans[i]); putchar('\n');
}
inline void clr() {
    for(int i = 0; i < 50; i++) {
        ok[i].clear(), dp[i].clear();
    }
    f.clear(), g.clear(), ori.clear(), mp.clear();
    int up = idx * 2 - 1;
    for(int i = 0; i < up; i++) {
        val[i] = nxt[i][0] = nxt[i][1] = 0;
    }
    for(int i = 0; i < idx; i++) {
        S[i] = "";
    }
    idx = 0;
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d%d", &_, &T);
    while(T--) {
        solve(), clr();
    }
    return 0;
}