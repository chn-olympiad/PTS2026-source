#include <bits/stdc++.h>

using namespace std;
const int N = 205, T = 105, K = 3005; 
int n, k, dis[N*T*K*2], ps[N][2], ct[N][2], vs[N][2], nxt[N], op[N][2], tv[N]; 
int pre[N*T*K*2], ft, ed, q[N*T*K*2]; 
string s; 

inline void dec (int id, int &x, int &y, int &z, int &o) {
    o = id%2; id /= 2; 
    z = id%K; id /= K; 
    y = id%T; id /= T; 
    x = id; 
}
inline int cd (int x, int y, int z, int o) {
    return ((x*T+y)*K+z)*2+o; 
}

void upd (int x, int y, int z, int o, int t, int p) {
    if (y > 100 || z > k) return;
    int nt = cd(x, y, z, o); 
    if (dis[nt] > dis[t]+1) {
        dis[nt] = dis[t]+1; pre[nt] = t*2+p; 
        q[++ed] = nt; 
    }  
}

void chk (string t, int l, int r, int &x, int &y) {
    int len = t.size()-1; 
    for (int i = l;i <= r;i++) {
        for (int j = i;j <= len;j++) {
            if (t[j] != s[j-i+1]) {
                if (t[j] < s[j-i+1]) {
                    x++; y += len-j+1; 
                }
                break; 
            }
            y++; 
        }
    }
}

void solve () {
    cin >> n >> k >> s; 
    s = "."+s; 
    nxt[0] = 0; nxt[1] = 0; 
    for (int i = 2, j = 0;i <= n;i++) {
        while (j && s[i] != s[j+1]) j = nxt[j];  
        if (s[i] == s[j+1]) ++j; 
        nxt[i] = j; 
    }
    memset(dis, 0x3f, sizeof dis); 
    memset(ct, 0, sizeof ct); memset(vs, 0, sizeof vs); memset(op, 0, sizeof op); 
    memset(tv, 0, sizeof tv); 
    for (int i = 0;i < n;i++) {
        for (char o : {'0', '1'}) {
            int j = i; 
            while (j && s[j+1] != o) j = nxt[j]; 
            if (s[j+1] == o) j++; 
            string tmp = "."; 
            for (int z = 1;z <= i;z++) tmp += s[z]; 
            tmp += o; 
            chk(tmp, 1, i+1-j, ct[i][o-'0'], vs[i][o-'0']);
            if (j == n) {
                j = nxt[j]; 
                op[i][o-'0'] = 1; 
                chk(tmp, 2, i+1-j, ct[i][o-'0'], vs[i][o-'0']); 
                vs[i][o-'0'] += n-1; 
            } 
            ps[i][o-'0'] = j; 
        }
        string tmp = "."; 
        for (int z = 1;z <= i;z++) tmp += s[z]; 
        int dl = 0; 
        chk(tmp, 1, i, dl, tv[i]); 
    }
    q[ft = ed = 1] = 0; 
    dis[0] = 0; 
    while (ft <= ed) {
        int t = q[ft++];  
        int x, y, z, o; dec(t, x, y, z, o); 
        for (int p : {0, 1}) {
            upd(ps[x][p], y+ct[x][p], z+vs[x][p]+y, o|op[x][p], t, p); 
        }
    } 
    int nw = -1, sm = 1e9; 
    for (int i = 0;i < n;i++) {
        for (int j = 0;j <= 100;j++) {
            for (int z = 0;z <= k;z++) {
                int t = cd(i, j, z, 1); 
                if (tv[i]+z == k) {
                    if (dis[t] < sm) {
                        sm = dis[t]; nw = t; 
                    }
                }
            }
        }
    }
    if (nw == -1) {
        cout << "Impossible\n"; 
        return; 
    }
    vector <int> ans; 
    while (nw != 0) {
        ans.push_back(pre[nw]%2); 
        nw = pre[nw]/2; 
    }
    reverse(ans.begin(), ans.end()); 
    for (int i : ans) cout << i; cout << "\n"; 
}

int main () {
    freopen("string.in", "r", stdin); 
    freopen("string.out", "w", stdout); 
    // auto ST = clock(); 
    int c, T; cin >> c >> T; 
    while (T--) solve();
    // auto ED = clock(); 
    // cerr << (ED-ST)*1.0/CLOCKS_PER_SEC;  
    return 0; 
}