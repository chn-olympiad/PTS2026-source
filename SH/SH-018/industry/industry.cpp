#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5+10;
int dep[N], n, m, lca[N][20], d[N], _rt, hsh[N], mxd[N];
vector<int> mp[N];

void dfs(int x,int fa){
    dep[x] = dep[fa]+1;
    lca[x][0] = fa;
    for(int i = 1; i <= 19; i++) lca[x][i] = lca[lca[x][i-1]][i-1];
    for(auto v : mp[x]){
        if(v == fa) continue;
        dfs(v,x);
    }
}

int getlca(int x,int y){
   if(dep[x] < dep[y]) swap(x,y);
   for(int i = 19; i >= 0; i--)
       if(dep[lca[x][i]] >= dep[y]) x = lca[x][i];
   if(x==y)return x;
   for(int i = 19; i >= 0; i--){
       if(lca[x][i] != lca[y][i]){
           x = lca[x][i];
           y = lca[y][i];
       }
   }
   return lca[x][0];
}

int ffl[N];

vector<int> pos[N];
void dfs2(int x,int fa){
    ffl[x] = fa;
    mxd[x] = 1;
    for(auto v : mp[x]){
        if(v==fa)continue;
        dfs2(v,x);
        mxd[x] = max(mxd[x],mxd[v]+1);
    }
    pos[mxd[x]].push_back(x);
}

struct X{
    int h;
    int len;
    vector<int> a;
}val[N];

vector<X> sk;

int rk[N], cnt;

bool cmp(X a,X b){
    for(int i = 0; i < min(a.len,b.len); i++){
        if(a.a[i] != b.a[i]){
            return a.a[i] < b.a[i];
        }
    }
    if(a.len != b.len) return a.len < b.len;
    return a.h < b.h;
}

bool eq(X a,X b){
    if(a.len != b.len) return 0;
    for(int i = 0; i < min(a.len,b.len); i++)
        if(a.a[i] != b.a[i])
            return 0;
    return 1;
}

void gettt(int n){
    for(int i = 1; i <= n; i++){
        if(pos[i].size() == 0) break;
        for(auto u : pos[i]){
            val[u].a.clear();
            val[u].len = 0;
            val[u].h = u;
            for(auto v : mp[u]){
                if(v == ffl[u]) continue;
                val[u].a.push_back(rk[v]);
                val[u].len++;
            }
            sort(val[u].a.begin(),val[u].a.end(),greater<int>());
            sk.push_back(val[u]);
        }
        sort(sk.begin(),sk.end(),cmp);
        cnt += sk.size();
        int now = cnt;
        rk[sk[sk.size()-1].h] = now;
        for(int i = sk.size()-2; i >= 0; i--){
            --now;
            if(eq(sk[i],sk[i+1])){
                rk[sk[i].h] = rk[sk[i+1].h];
            } else {
                rk[sk[i].h] = now;
            }
        }
        sk.clear();
    }
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    cin >> c >> n;
    for(int i = 1; i < n; i++){
        int u, v;
        cin >> u >> v;
        mp[u].push_back(v);
        mp[v].push_back(u);
        d[v]++;
        d[u]++;
    }
    if(c == 1) for(int i = 1; i <= n; i++) if(d[i] == n-1) _rt = i;
    dfs(1,0);
    cin >> m;
    for(int i = 1; i <= m; i++){
        int s, t, x, y, r, ans = 0;
        cin >> s >> t >> x >> y >> r;
        if(c == 1){
            vector<int> r1;
            vector<int> r2;
            if(s == t){
                cout << "1\n";
                continue;
            }
            r1.push_back(s);
            r2.push_back(t);
            if(s == _rt || t == _rt){
                if(x==1){
                    r1.push_back(t);
                }
                if(y==1){
                    r2.push_back(s);
                }
            } else {
                if(x == 1){
                    r1.push_back(_rt);
                    r1.push_back(t);
                }
                if(y==1){
                    r2.push_back(s);
                    r2.push_back(_rt);
                }
            }
            for(auto x : r1){
                for(auto y : r2){
                    int l = getlca(x,y);
                    ans += ((dep[x]+dep[y]-dep[l]*2+1)<=r);
                }
            }
            cout << ans << "\n";
            continue;
        }
        if(c == 2){
            if(x == y && x == 1){
                cout << dep[s]+dep[t]-dep[getlca(s,t)]*2+1 << "\n";
            } else {
                if(x == 1 || y == 1 || s == t){
                    cout << "1\n";
                } else {
                    cout << "0\n";
                }
            }
            continue;
        }
        if(c <= 8 && c >= 5){
            for(int j = 1; j <= n; j++) pos[j].clear();
            cnt = 0;
            dfs2(s,0);
            gettt(n);
            cout << (cnt-rk[t]+1 <= r) << "\n";
            continue;
        }
    }
}