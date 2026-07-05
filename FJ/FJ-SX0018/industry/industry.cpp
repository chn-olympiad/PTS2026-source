#include<bits/stdc++.h>

using namespace std;

const int N = 1e5+9, M = 2*N+9;
const int N2 = 2009, L = 3*N+9;

int Tid;
int n, q;
int he[N], ne[M], to[M], ecnt;
int qx[N], qy[N], qa[N], qb[N], qr[N];

void add(int x, int y){
    ne[++ecnt] = he[x];
    he[x] = ecnt;
    to[ecnt] = y;
}

int nwx;
vector<int> f[N];
int g[N2][N2];
map<vector<int>, int> mp;
int m;
vector<int> lsh[L];

int gid(vector<int> x){
    if(mp.count(x)) return mp[x];
    lsh[++m] = x;
    return mp[x] = m;
}

void dfs(int x, int fa){
    f[x].clear();
    for(int i = he[x]; i; i = ne[i]){
        int j = to[i];
        if(j == fa) continue;
        dfs(j, x);
        f[x].push_back(g[nwx][j]);
    }
    sort(f[x].begin(), f[x].end());
    g[nwx][x] = gid(f[x]);
}

// queue<int> que;
vector<int> dq;
int rk[L];

bool check(int x, int y){
    sort(lsh[x].begin(), lsh[x].end(), [](const int cx, const int cy){
        return rk[cx] < rk[cy];
    });
    sort(lsh[y].begin(), lsh[y].end(), [](const int cx, const int cy){
        return rk[cx] < rk[cy];
    });
    for(int i = 0; i < min(lsh[x].size(), lsh[y].size()); i++){
        if(lsh[x][i] == lsh[y][i]) continue;
        if(rk[lsh[x][i]] < rk[lsh[y][i]]) return 1;
        else return 0;
    }
    return (lsh[x].size() > lsh[y].size());
}

int F(int x, int y){
    int ans = 1;
    for(int i = 1; i <= n; i++){
        ans += (rk[g[x][i]] < rk[g[x][y]]);
    }
    return ans;
}

int F1(int x, int y, int rt){
    if(x == rt){
        if(y == rt) return 1;
        else return 2;
    }else{
        if(y == rt) return 2;
        else if(y == x) return 1;
        return 3;
    }
}

int main(){

    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    scanf("%d", &Tid);
    scanf("%d", &n);
    for(int i = 1, x = 0, y = 0; i < n; i++){
        scanf("%d%d", &x, &y);
        add(x, y); add(y, x);
    }
    scanf("%d", &q);
    for(int i = 1; i <= q; i++){
        scanf("%d%d%d%d%d", &qx[i], &qy[i], &qa[i], &qb[i], &qr[i]);
    }

    if(Tid == 1){
        int rt = 0;
        for(int i = 1; i <= n; i++){
            if(ne[he[i]]){
                rt = i;
                // cerr<<"a"<<endl;
            }
        }
        // cerr<<rt<<endl;
        // cerr<<q<<endl;
        for(int i = 1; i <= q; i++){
            int x = qx[i], y = qy[i];
            set<int> sa, sb;
            if(qa[i] == 0){
                sa.insert(x);
            }else{
                if(x == y) sa.insert(x);
                else{
                    sa.insert(x);
                    sa.insert(y);
                    sa.insert(rt);
                }
            }
            if(qb[i] == 0){
                sb.insert(y);
            }else{
                if(x == y) sb.insert(x);
                else{
                    sb.insert(x);
                    sb.insert(y);
                    sb.insert(rt);
                }
            }
            int ans = 0;
            for(int j : sa){
                for(int k : sb){
                    ans += (F1(j, k, rt) <= qr[i]);
                }
            }
            printf("%d\n", ans);
        }
        return 0;
    }

    if(5 <= Tid && Tid <= 8){
        for(int i = 1; i <= n; i++){
            nwx = i;
            dfs(i, 0);
        }
        // cerr<<m<<endl;

        for(int i = 1; i <= m; i++){
            if(dq.empty()){
                dq.push_back(i);
                continue;
            }
            int l = 0, r = dq.size(), mid = 0;
            while(l < r){
                mid = (l+r)/2;
                if(check(dq[mid], i)){
                    l = mid+1;
                }else{
                    r = mid;
                }
            }
            dq.insert(dq.begin()+l, i);
            for(int j = 0; j < dq.size(); j++){
                rk[dq[j]] = j+1;
            }
        }

        for(int i = 1; i <= q; i++){
            printf("%d\n", (int)(F(qx[i], qy[i]) <= qr[i]));
        }
        return 0;
    }

    return 0;
}