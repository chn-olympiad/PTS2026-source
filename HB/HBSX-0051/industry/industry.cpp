#include <bits/stdc++.h>
using namespace std;

struct node
{
    int siz;
    vector<node> s;
    node() {siz=0,vector<node>().swap(s);}
};
//0 =,1 <,2 >
int cmp(node a,node b) 
{
    int mxsiz = min(a.siz,b.siz);
    for(int i=1;i<=mxsiz;i++)
    {
        int now = cmp(a.s[i-1],b.s[i-1]);
        if(now == 1) return 1;
        if(now == 2) return 2;
    }
    if(a.siz == b.siz) return 0;
    else if(a.siz < b.siz) return 1;
    else return 2;
}
bool cmp1(node a,node b)
{
    if(cmp(a,b) <= 1) return 1;
    else return 0;
}

const int N = 1e5+10;
int cid;
int n,m;
vector<int> e[N];
int s,t,op0,op1,R,rt;
int fa[N],dep[N],dfn[N],siz[N],st[N][20],tot;
int id[N];
int lg[N];
node X[N];
pair<node,int> X1[N];
bool cmp2(pair<node,int> a,pair<node,int> b)
{
    int comp = cmp(a.first,b.first);
    // cout << a.first.siz << ' ' << a.second << ' ' << b.first.siz << ' ' << b.second << ' ' << comp << '\n';
    if(comp == 1) return 0;
    else if(comp == 2) return 1;
    else return a.second == t;
}

void dfs(int u,int f)
{
    dep[u] = dep[f] + 1;
    siz[u] = 1;
    dfn[u] = ++tot;
    st[tot][0] = f; 
    fa[u] = f;
    for(int v:e[u])
    {
        if(v == f) continue;
        dfs(v,u);
        siz[u] += siz[v];
    }
}
void dfs1(int u,int f)
{
    X[u] = node();
    for(int v:e[u])
    {
        if(v == f) continue;
        dfs1(v,u);
    }
    for(int i=dfn[u]+1;i<dfn[u]+siz[u];i++)
    {
        X[u].s.push_back(X[id[i]]);
        X[u].siz++;
    }
    stable_sort(X[u].s.begin(),X[u].s.end(),cmp1);
}

int mx(int u,int v)
{
    return dfn[u] < dfn[v]?u:v;
}
void init_st()
{
    for(int i=2;i<=n;i++) lg[i] = lg[i>>1] + 1;
    for(int l=1;l<=lg[n];l++)
    {
        for(int i=1;i+(1<<l)-1<=n;i++)
        {
            st[i][l] = mx(st[i][l-1],st[i+(1<<(l-1))][l-1]);
        }
    }
}
int lca(int u,int v)
{
    if(u == v) return u;
    if((u = dfn[u]) > (v = dfn[v])) swap(u,v);
    u++;
    return mx(st[u][lg[v-u+1]],st[v-(1<<lg[v-u+1])+1][lg[v-u+1]]);
}


inline void solve()
{
    cin >> s >> t >> op0 >> op1 >> R;
    if(s == t)
    {
        cout << "1\n";
        return;
    }
    if(cid == 1)
    {
        if(op0 == 0)
        {
            if(op1 == 0)
            {
                if(s == rt) // t != rt
                {
                    if(R == 1) cout << "0\n";
                    else cout << "1\n";
                    return;                    
                }
                else if(t == rt) // s != rt
                {
                    if(R == 1) cout << "0\n";
                    else cout << "1\n";
                    return;
                }
                else // s != rt,t != rt,s != t
                {
                    if(R <= 2) cout << "0\n";
                    else cout << "1\n";
                    return;
                }
            }
            else
            {
                if(s == rt)
                {
                    if(R == 1) cout << "1\n";
                    else cout << "2\n";
                }
                else if(t == rt)
                {
                    if(R == 1) cout << "1\n";
                    else cout << "2\n";
                }
                else
                {
                    if(R == 1) cout << "1\n";
                    else if(R == 2) cout << "2\n";
                    else cout << "3\n";
                }
            }
        }
        else
        {
            if(op1 == 0)
            {
                if(s == rt)
                {
                    if(R == 1) cout << "1\n";
                    else cout << "2\n";
                }
                else if(t == rt)
                {
                    if(R == 1) cout << "1\n";
                    else cout << "2\n";
                }
                else
                {
                    if(R == 1) cout << "1\n";
                    else if(R == 2) cout << "2\n";
                    else cout << "3\n";
                }
            }
            else
            {
                if(s == rt)
                {
                    if(R == 1) cout << "2\n";
                    else cout << "4\n";
                }
                else if(t == rt)
                {
                    if(R == 1) cout << "2\n";
                    else cout << "4\n";
                }
                else
                {
                    if(R == 1) cout << "3\n";
                    else if(R == 2) cout << "7\n";
                    else cout << "9\n";
                }
            }
        }
    }
    else if(cid == 2)
    {
        if(op0 == 0 && op1 == 0)
        {
            cout << "0\n";
        }
        else if(op0 == 1 && op1 == 1)
        {
            int ans = 0,lc=lca(s,t);
            ans = dep[s] + dep[t] - dep[lc] - dep[fa[lc]];
            cout << ans << '\n';
        }
        else
        {
            cout << "1\n";
        }
        return;
    }
    else if(cid >= 5 && cid <= 6)
    {
        tot = 0;
        dfs(s,0);
        dfs1(s,0);
        for(int i=1;i<=n;i++)
        {
            X1[i] = {X[i],i};
            // cout << i << ' ' << X[i].siz << '\n';
        }
        stable_sort(X1+1,X1+n+1,cmp2);
        for(int i=1;i<=R;i++)
        {
            if(X1[i].second == t)
            {
                cout << "1\n";
                return;
            }
            // cout << X1[i].second << ' ';
        }
        cout << "0\n";
    }
}

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin >> cid >> n;
    for(int i=1,u,v;i<n;i++)
    {
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    if(cid == 1) for(int i=1;i<=n;i++) if(e[i].size() == n-1) rt=i;
    if(cid == 2) 
    {
        dfs(1,0);
        init_st();
    }
    cin >> m;
    while(m--)
    {
        solve();
    }
}