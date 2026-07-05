#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 1e5+10;
int c,n,m,u,v,o1,o2,r,s,t;
vector <int> ve[N];
namespace Sub1{
    int root;
    int cal(int x,int y){
        if(x == root || y == root){
            if(x == root){
                return (y == root ? 1 : 2);
            }else{
                if(y == x)
                    return 1;
                else if(y == root)
                    return 2;
                else
                    return 3;
            }
        }else{
            if(x == y)
                return 1;
            else
                return 3;
        }
    }
    void solve(){
        cin >> m;
        for(int i = 1;i <= n;i++)
            if(ve[i].size() > 1){
                root = i;
            }
        int cnt = 0;
        while(m--){
                cnt++;
            cin >> s >> t >> o1 >> o2 >> r;
            int num = 0;
            if(o1 && o2){
                if(s==t){
                    num += (cal(s,t)<=r);
                }else if(root == s || root == t){
                    num += (cal(t,t)<=r)+(cal(t,s)<=r)+(cal(s,s)<=r)+(cal(s,t)<=r);
                }else{
                    num += (cal(root,t)<=r)+(cal(root,s)<=r)+(cal(root,root)<=r)
                          +(cal(s,t)<=r)+(cal(s,root)<=r)+(cal(s,s)<=r)
                          +(cal(t,root)<=r)+(cal(t,t)<=r)+(cal(t,s)<=r);
                }
            }else if(o1){
                if(s==t){
                    num += (cal(s,t)<=r);
                }else if(root == s || root == t){
                    num += (cal(t,t)<=r)+(cal(s,t)<=r);
                }else{
                    num += (cal(root,t)<=r)+(cal(t,t)<=r)+(cal(s,t)<=r);
                }
            }else if(o2){
                if(s==t){
                    num += (cal(s,t)<=r);
                }else if(root == s || root == t){
                    num += (cal(s,t)<=r)+(cal(s,s)<=r);
                }else{
                    num += (cal(s,root)<=r)+(cal(s,t)<=r)+(cal(s,s)<=r);
                }
            }else{
                num += (cal(s,t)<=r);
            }

            cout << num << '\n';

        }
    }
}
namespace Sub2{
    int top[N],sz[N],hson[N],dep[N],fa[N];
    void dfs1(int u,int f = 0){
        fa[u] = f;
        dep[u] = dep[f]+1;
        int maxn = 0,id = 0;
        for(int v : ve[u]){
            if(v != f){
                dfs1(v,u);
                sz[u] += sz[v];
                if(maxn < sz[v])
                    maxn = sz[v],id = v;
            }
        }
        hson[u] = id;
    }
    void dfs2(int u,int f = 0){
        if(hson[u]){
            top[hson[u]] = u;
            dfs2(hson[u],u);
        }
        for(int v : ve[u]){
            if(v != f && v != hson[u]){
                top[v] = v;
                dfs2(v,u);
            }
        }
    }
    int lca(int u,int v){
        while(top[u] != top[v]){
            if(dep[top[u]] > dep[top[v]])
                u = fa[top[u]];
            else
                v = fa[top[v]];
        }
        return dep[u] > dep[v] ? v : u;
    }
    void solve(){
        cin >> m;
        dfs1(1);
        top[1] = 1;
        dfs2(1);
        while(m--){
            cin >> s >> t >> o1 >> o2 >> r;
            if(o1 && o2){
                int lc = lca(s,t);
                cout << dep[s]+dep[t]-dep[lc]*2+1<<'\n';
            }else if(o1 || o2)
                cout << 1 << '\n';
            else
                cout << (s == t) << '\n';
        }
    }
}
namespace Sub3{
    void solve(){

    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> c;
    cin >> n;
    for(int i = 1;i < n;i++)
        cin >> u >> v,ve[u].push_back(v),ve[v].push_back(u);
    if(c == 1){
        Sub1::solve();
    }else if(c == 2){
        Sub2::solve();
    }
    return 0;
}
