#include<bits/stdc++.h>

using namespace std;

const int maxn = 1e5 + 5;

int c0, n, m, fa, tx;
int a[5], b[5], c[5][5];
long long sz[maxn], s2[maxn], dep[maxn];

vector<int> e[maxn];

void dfs(int x, int fa){
    s2[x] = 1, sz[x] = 0;
    if(e[x].size() == 1 && e[x][0] == fa) sz[x] = 1;
    for(int g : e[x]){
        if(g != fa){
            dfs(g, x);
            s2[x] += s2[g];
            (sz[g] > 1 ? sz[x] += sz[g] * 2 : sz[x] += s2[g]);
        }
    }
}

bool C(int x, int y, int r){
    dfs(x, 0);
    int sum = 0;
    for(int i = 1; i <= n; i++){
        sum += (sz[i] > sz[y]);
    }
    for(int i = 1; i <= n; i++){
        sz[i] = s2[i] = 0;
    }
    return (sum + 1) <= r;
}

int main(){
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c0 >> n;
    int f1 = 1, f2 = 1, p1, p2;
    for(int i = 1, u, v; i < n; i++){
        cin >> u >> v;
        if(i == 1) p1 = u, p2 = v;
        e[u].push_back(v), e[v].push_back(u);
        if(u != p1 && v != p1) f1 = 0;
        if(u != p2 && v != p2) f2 = 0;
    }
    if(f1) fa = 1, tx = p1;
    if(f2) fa = 1, tx = p2;
    cin >> m;
    for(int i = 1, s, t, ox, oy, r; i <= m; i++){
        cin >> s >> t >> ox >> oy >> r;
        if(s == t){
            cout << "1\n";
            continue;
        }
        if(fa){
            for(int i = 1; i <= 3; a[i] = b[i] = 0, i++){
            }
            if(tx == s){
                a[2] = s, b[3] = t;
            } else if(tx == t){
                a[1] = s, b[2] = t;
            } else {
                a[1] = s, b[3] = t;
            }
            if(ox) a[2] = tx, a[3] = t;
            if(oy) b[2] = tx, b[1] = s;
            c[1][3] = 3, c[1][2] = 2, c[1][1] = 1;
            c[2][1] = c[2][3] = 2, c[2][2] = 1;
            c[3][1] = 3, c[3][2] = 2, c[3][3] = 1;
            int tot = 0;
            for(int x = 1; x <= 3; x++){
                if(!a[x]) continue;
                if(x == 1 && a[2] == a[1]) continue;
                if(x == 3 && a[3] == a[2]) continue;
                for(int y = 1; y <= 3; y++){
                    if(!b[y]) continue;
                    if(y == 1 && b[2] == b[1]) continue;
                    if(y == 3 && b[3] == b[2]) continue;
                    tot += (c[x][y] <= r);
                }
            }
            cout << tot << '\n';
            continue;
        }
        if(!ox && !oy){
            // if(n <= 2000){
                cout << C(s, t, r) << '\n';
            // }
            continue;
        }
    }
    return 0;
} 