#include<bits/stdc++.h>
#define pb emplace_back
#define all(x) x.begin(),x.end()
#define sz(x) ((int)x.size())
#define ll long long
using namespace std;
const int N=1e5+10;
int n,q;
vector<int> g[N];
namespace sub1{
    const int N=2010;
    int rk[N],len[N],fa[N],rks[N],son[N],sz[N];
    vector<int> op[N];
    multiset<int,greater<int> > v[N];
    void dfs(int now,int f)
    {
        len[now]=1;
        fa[now]=f;
        son[now]=0;
        sz[now]=1;
        for(auto to:g[now])
        {
            if(to==f) continue;
            dfs(to,now);
            sz[now]+=sz[to];
            len[now]=max(len[now],len[to]+1);
            if(sz[to]>sz[son[now]]) son[now]=to;
        }
    }
    void solve()
    {
        while(q--)
        {
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            dfs(s,0);
            int tot=0;
            for(int i=1;i<=n;i++) rk[i]=0;
            for(int i=1;i<=n;i++) op[i].clear(),v[i].clear();
            for(int i=1;i<=n;i++) op[len[i]].pb(i);
            vector<int> gt;
            for(int i=1;i<=n;i++)
            {
                if(!sz(op[i])) continue;
                for(auto o:op[i])
                {
                    if(son[o])
                    {
                        swap(v[o],v[son[o]]);
                        for(auto to:g[o])
                        {
                            if(to==fa[o]||to==son[o]) continue;
                            for(auto oo:v[to]) v[o].insert(oo);
                        }
                    }
                }
                sort(all(op[i]),[&](int i,int j){return v[i]<v[j];});
                rk[op[i][0]]=++tot;
                for(int j=1;j<sz(op[i]);j++)
                {
                    if(v[op[i][j]]==v[op[i][j-1]]) rk[op[i][j]]=tot;
                    else rk[op[i][j]]=++tot;
                }
                for(auto o:op[i]) v[o].insert(rk[o]);
            }
            int ss=0,nw=1;
            int sum=1;
            for(int i=1;i<=n;i++) sum+=(rk[i]>rk[t]);
            cout<<(sum<=r)<<"\n";
        }
    }
}
namespace sub2{
    int calc(int a,int b,int x,int r)
    {
        int rk;
        if(a==x)
        {
            if(b==x) rk=1;
            else rk=2;
        }
        else{
            if(b==a) rk=1;
            else if(b==x) rk=2;
            else rk=3;
        }
        return rk<=r;
    }
    void solve()
    {
        int x=1;
        for(int i=1;i<=n;i++) if(sz(g[i])>1) x=i;
        while(q--)
        {
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            vector<int> s1,s2;
            if(o1)
            {
                if(s==t) s1.pb(s);
                else{
                    if(s!=x&&t!=x) s1.pb(s),s1.pb(t),s1.pb(x);
                    else 
                    {
                        s1.pb(s),s1.pb(t);
                    }
                }
            }
            else s1.pb(s);
            if(o2)
            {
                if(s==t) s2.pb(s);
                else{
                    if(s!=x&&t!=x) s2.pb(s),s2.pb(t),s2.pb(x);
                    else 
                    {
                        s2.pb(s),s2.pb(t);
                    }
                }
            }
            else s2.pb(t);
            int ans=0;
            for(auto a:s1)
            {
                for(auto b:s2) ans+=calc(a,b,x,r);
            }
            cout<<ans<<"\n";
        }
    }
}
namespace sub3{
    int st[N][21],idx,dfn[N],dep[N];
    void dfs(int now,int fa)
    {
        dfn[now]=++idx;
        st[idx][0]=fa;
        dep[now]=dep[fa]+1;
        for(auto to:g[now])
        {
            if(to==fa) continue;
            dfs(to,now);
        }
    }
    inline int cmp(int x,int y)
    {
        return dfn[x]<dfn[y]?x:y;
    }
    void init()
    {
        dfs(1,0);
        for(int i=1;i<=20;i++)
        {
            for(int j=1;j+(1<<i)-1<=n;j++)
            {
                st[j][i]=cmp(st[j][i-1],st[j+(1<<(i-1))][i-1]);
            }
        }
    }
    inline int query(int l,int r)
    {
        int len=__lg(r-l+1);
        return cmp(st[l][len],st[r-(1<<len)+1][len]);
    }
    inline int lca(int x,int y)
    {
        if(x==y) return x;
        int l=dfn[x],r=dfn[y];
        if(l>r) swap(l,r);
        l++;
        return query(l,r);
    }
    inline int dis(int x,int y)
    {
        return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
    }
    void solve()
    {
        init();
        while(q--)
        {
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            if(!o1&&!o2) cout<<(s==t)<<"\n";
            else{
                if(o1&&o2) cout<<dis(s,t)<<"\n";
                else cout<<1<<"\n";
            }
        }
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;cin>>c;
    cin>>n;
    int u,v;
    for(int i=1;i<n;i++) cin>>u>>v,g[u].pb(v),g[v].pb(u);
    cin>>q;
    if(c>=5&&c<=8) sub1::solve();
    else{
        if(c==1) sub2::solve();
        else if(c==2){
            sub3::solve();
        }
    }
    return 0;
}