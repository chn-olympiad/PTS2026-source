#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 3;
int n, m;
vector<int> t[N];


namespace solve1{
    int rt;
    int calc(int u, int v, int r){
        if(r == 1)
            return (u == v);
        if(r == 2)
            return (u == rt) || (v == rt) || (v == u);
            // if(u == rt)
                // return 1;
            // else return (v == rt) | (v == u); 
        return 1;
    }
    void main(){
        for(int i = 1; i <= n; i++)
            if(t[i].size() == n - 1)rt = i;
        cin >> m;
        
        int st[4], sx[4], sy[4];
        int pt, px, py;
        for(int i = 1; i <= m; i++){
            int s, t, ox, oy, r;cin >> s >> t >> ox >> oy >> r;
            pt = px = py = 0;
            st[++pt] = s;
            if(s != t)st[++pt] = t;
            if(s != rt && t != rt)st[++pt] = rt;
            if(ox == 0)sx[++px] = s;
            else sx[1] = st[1], sx[2] = st[2], sx[3] = st[3], px = pt;
            if(oy == 0)sy[++py] = t;
            else sy[1] = st[1], sy[2] = st[2], sy[3] = st[3], py = pt;
            int res = 0;
            for(int i = 1; i <= px; i++)
                for(int j = 1; j <= py; j++)
                    res += calc(sx[i], sy[j], r);
            printf("%d\n", res);
            // sx.clear(), sy.clear(), st.clear();
        }
    }
}

namespace solve2{

    int st[N][21], dep[N];

    void dfs(int u, int fa){
        st[u][0] = fa;
        for(int i = 1; i <= 20; i++)
            st[u][i] = st[st[u][i - 1]][i - 1];
        dep[u] = dep[fa] + 1;
        for(int v: t[u]){
            if(v == fa)continue;
            dfs(v, u);
        }
    }

    int getlca(int u, int v){
        if(dep[u] < dep[v])swap(u, v);
        int d = dep[u] - dep[v];
        for(int i = 20; ~i; i--)
            if((d >> i) & 1)u = st[u][i];
        if(u == v)return u;
        for(int i = 20; ~i; i--)
            if(st[u][i] != st[v][i])
                u = st[u][i], v = st[v][i];
        return st[u][0];
    }

    int dis(int u, int v){
        int lca = getlca(u, v);
        return dep[u] + dep[v] - 2 * dep[lca] + 1;
    }

    void main(){
        cin >> m;
        dfs(1, 0);
        for(int i = 1; i <= m; i++){
            int s, t, ox, oy, r;cin >> s >> t >> ox >> oy >> r;
            if(s == t)printf("1\n");
            else{
                if(ox == 0 && oy == 0)printf("0\n");
                if(ox == 0 && oy == 1)printf("1\n");
                if(ox == 1 && oy == 0)printf("1\n");
                if(ox == 1 && oy == 1)printf("%d\n", dis(s, t));
            }
        }
    }
}

namespace solve3{
    
    string s[N];

    vector<int> sub[N];

    void dfs(int u, int fa){
        sub[u].clear();
        s[u] = "()";
        for(int v: t[u]){
            if(v == fa)continue;
            dfs(v, u);
            for(int x: sub[v])sub[u].emplace_back(x);
            sub[u].emplace_back(v);
        }
        if(sub[u].size()){
            vector<string> tmp;
            for(int x: sub[u])tmp.push_back(s[x]);
            sort(tmp.begin(), tmp.end());
            s[u] = "(";
            for(string x: tmp)s[u] += x;
            s[u] += ")";
        }
        // s[u] = s[u].substr(0, min((int)s[u].size(), 10));
    }

    

    int rk[3000][3000];
    int seq[N];

    void main(){
        for(int i = 1; i <= n; i++){
            // cerr<<i<<endl;
            dfs(i, 0);
            for(int j = 1; j <= n; j++)seq[j] = j;
            sort(seq + 1, seq + n + 1, [&](const int &x, const int &y){
                return s[x] < s[y];
            });
            for(int j = 1; j <= n; j++)
                rk[i][seq[j]] = j;
        }
        cin >> m;
        for(int i = 1; i <= m; i++){
            int s, t, ox, oy, r;cin >> s >> t >> ox >> oy >> r;
            printf("%d\n", (rk[s][t] <= r));
        }
    }
}

main(){
    freopen("industry.in", "r", stdin), freopen("industry.out", "w", stdout);
    int sid; cin >> sid;
    cin >> n;
    for(int i = 1; i < n; i++){
        int u, v;cin >> u >> v;
        t[u].emplace_back(v), t[v].emplace_back(u);
    }

    if(sid == 1)solve1::main();
    else if(sid == 2)solve2::main();
    else solve3::main();
}