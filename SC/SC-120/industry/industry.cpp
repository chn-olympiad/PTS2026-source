#include <bits/stdc++.h>
using namespace std;
const int N = 1e5+4;
int n, m, head[N], cnt, u, v, o1, o2, r;
struct edge{
    int to, nxt;
}e[N<<1];
inline void addedge(int u, int v){
    e[++cnt] = {v, head[u]};
    head[u] = cnt;
}
namespace sol1{
    int d[N], x, tmp1[4], tot1, tmp2[4], tot2;
    inline int f(int a, int b){
        if (a==b) return 1;
        if (a==x) return 2;
        if (b==x) return 2;
        return 3;
    }
    void main(){
        for (int i=1;i<n;++i){
            cin >> u >> v;
            addedge(u, v), addedge(v, u);
            ++d[u], ++d[v];
        }
        for (int i=1;i<=n;++i) if (d[i]==n-1) {
            x = i;
            break;
        }
        cin >> m;
        while (m--){
            cin >> u >> v >> o1 >> o2 >> r;
            if (o1&&u!=v){
                tot1 = 2;
                tmp1[1] = u, tmp1[2] = v;
                if (u!=x&&v!=x) tmp1[++tot1] = x;
            }
            else tmp1[tot1=1] = u;
            if (o2&&u!=v){
                tot2 = 2;
                tmp2[1] = u, tmp2[2] = v;
                if (u!=x&&v!=x) tmp2[++tot2] = x;
            }
            else tmp2[tot2=1] = v;
            int ans = 0;
            for (int i=1;i<=tot1;++i)
                for (int j=1;j<=tot2;++j)
                    if (f(tmp1[i], tmp2[j])<=r) ++ans;
            cout << ans << '\n';
        }
    }
}
namespace sol2{
    int dep[N], f[19][N];
    void dfs(int x){
        for (int i=head[x];i;i=e[i].nxt){
            if (e[i].to!=f[0][x]){
                f[0][e[i].to] = x;
                dep[e[i].to] = dep[x] + 1;
                dfs(e[i].to);
            }
        }
    }
    inline int lca(int x, int y){
        if (dep[x]<dep[y]) swap(x, y);
        int k = dep[x]-dep[y];
        for (int i=0;i<19;++i){
            if (k>>i&1) x = f[i][x];
        }
        if (x==y) return x;
        for (int i=18;i>=0;--i){
            if (f[i][x]!=f[i][y]){
                x = f[i][x];
                y = f[i][y];
            }
        }
        return f[0][x];
    }
    void main(){
        for (int i=1;i<n;++i){
            cin >> u >> v;
            addedge(u, v), addedge(v, u);
        }
        dep[1] = 1;
        dfs(1);
		cin >> m;
        for (int i=1;i<=18;++i)
            for (int j=1;j<=n;++j)
                f[i][j] = f[i-1][f[i-1][j]];
        while (m--){
            cin >> u >> v >> o1 >> o2 >> r;
            if (o1&&o2){
                int tmp = lca(u, v);
                cout << dep[u]+dep[v]-dep[tmp]*2+1 << '\n';
            }
            else if (o1^o2) cout << "1\n";
            else cout << "0\n";
        }
    }
}
namespace sol3{
    struct node{
        vector<node> s;
        bool operator==(const node &other)const{
            if (s.size()!=other.s.size()) return 0;
            for (int i=0;i<s.size();++i)
                if (!(s[i]==other.s[i])) return 0;
            return 1;
        }
        bool operator>(const node &other)const{
            int mn = min(s.size(), other.s.size());
            for (int i=0;i<mn;++i)
                if (!(s[i]==other.s[i]))
                    return s[i]>other.s[i];
            return s.size()>other.s.size();
        }
    }a[12];
    vector<node> b[12];
    void dfs(int x, int fa){
        for (int i=head[x];i;i=e[i].nxt){
            if (e[i].to!=fa){
                dfs(e[i].to, x);
                for (auto j:b[e[i].to]) a[x].s.push_back(j);
            }
        }
        b[x] = a[x].s;
        b[x].push_back(a[x]);
        sort(a[x].s.begin(), a[x].s.end(), [&](const node &x, const node &y)->bool{
            return x>y;
        });
    }
    int f[12][12];
    void main(){
        for (int i=1;i<n;++i){
            cin >> u >> v;
            addedge(u, v), addedge(v, u);
        }
        for (int i=1;i<=n;++i){
            for (int j=1;j<=n;++j) a[j].s.clear(), b[j].clear();
            dfs(i, 0);
            for (int j=1;j<=n;++j){
                f[i][j] = 1;
                for (int k=1;k<=n;++k)
                    if (a[k]>a[j]) ++f[i][j];
            }
        }
        cin >> m;
        while (m--){
            cin >> u >> v >> o1 >> o2 >> r;
            cout << (f[u][v]<=r) << '\n';
        }
    }
}
int main(){
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c;
    cin >> c >> n;
    if (c==1) sol1::main();
    else if (c==2) sol2::main();
    else if (5<=c&&c<=6) sol3::main();
    return 0;
}