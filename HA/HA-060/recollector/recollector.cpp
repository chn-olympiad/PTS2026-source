#include<bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(),(x).end()
typedef long long ll;
#define infi 0x3f3f3f3f
#define infl 0x3f3f3f3f3f3f3f3f
typedef unsigned int uint;
typedef unsigned long long ull;
template<typename T,typename N>
void dmin(T&x,const N&y)
{
    if(x>y)
        x=y;
}
template<typename T,typename N>
void dmax(T&x,const N&y)
{
    if(x<y)
        x=y;
}
constexpr int mod=998244353,N=5000;
int inv[N+10];
void bf()
{
    int n;
    cin>>n;
    vector<vector<int> >G(n+10);
    vector<vector<int> >dp(n+10,vector<int>(n+10));
    for(int i=1,u,v;i<n;++i)
        cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
    int ans=0;
    vector<int>siz(n+10);
    auto dfs=[&](auto&&self,int u,int fa)->void
    {
        {
            auto it=find(all(G[u]),fa);
            if(it!=G[u].end())
                G[u].erase(it);
        }
        siz[u]=1;
        if(G[u].empty())
            dp[u][1]=1;
        else
        {
            for(int v:G[u])
                self(self,v,u),siz[u]+=siz[v];

            for(int v:G[u])
            {
                vector<int>sum(n+10);
                sum[0]=1;
                for(int w:G[u])
                    if(w!=v)
                    {
                        vector<int>aux(n+10);
                        for(int i=0;i<=n;++i)
                            for(int j=0;j+i<=n;++j)
                                aux[i+j]=(aux[i+j]+1LL*sum[i]*dp[w][j])%mod;
                        swap(sum,aux);
                    }
                for(int i=0;i<=n;++i)
                    for(int j=0;i+j<=n;++j)
                    {
                        int k=1LL*dp[v][i]*sum[j]%mod*i%mod*inv[i+j]%mod;
                        dp[u][i+1]=(dp[u][i+1]+1LL*k)%mod;
                        ans=(ans-1LL*k*siz[v])%mod;
                    }
            }
        }
        (ans+=siz[u]-1)%=mod;
        int tmp=0;
        for(int i=0;i<=n;++i)
            (tmp+=dp[u][i])%=mod;
        (tmp+=mod)%=mod;
        assert(tmp==1);
//        cerr<<"~"<<u<<endl;
//        for(int i=1;i<=n;++i)
//            cerr<<dp[u][i]<<" \n"[i==n];
    };
    dfs(dfs,1,0);
    cout<<(ans+mod)%mod<<endl;
//    assert(0);
}
void bf2()
{
    int n=1500;
//    cin>>n;
    vector<vector<int> >G(n+10);
    vector<vector<int> >dp(n+10);
    for(int i=1,u,v;i<n;++i)
        u=1,v=i+1,/*cin>>u>>v,*/G[u].push_back(v),G[v].push_back(u);
    int ans=0;
    vector<int>len(n+10),siz(n+10);
    auto dfs=[&](auto&&self,int u,int fa)->void
    {
//        cerr<<"~"<<u<<endl;
        {
            auto it=find(all(G[u]),fa);
            if(it!=G[u].end())
                G[u].erase(it);
        }
        len[u]=siz[u]=1;
        if(G[u].empty())
            dp[u].resize(3),dp[u][1]=1;
        else
        {
            int m=G[u].size(),sz=0;
            vector<vector<int> >pref(m+1);
            pref[0].resize(2);
            pref[0][0]=1;
            for(int i=0;i<m;++i)
            {
                int v=G[u][i];
                self(self,v,u),dmax(len[u],len[v]+1),siz[u]+=siz[v];
                pref[i+1].resize(sz+len[v]+3);
//                cerr<<v<<' '<<dp[v].size()<<' '<<len[v]<<endl;
                for(int x=0;x<=sz;++x)
                    for(int y=0;y<=len[v];++y)
                    {
//                        cerr<<"doin "<<v<<' '<<y<<' '<<len[v]<<endl;
                        pref[i+1][x+y]=(pref[i+1][x+y]+1LL*pref[i][x]*dp[v][y])%mod;
                    }
                sz+=len[v];
            }
            dp[u].resize(len[u]+3);
//            return;
            int sz2=0;
            vector<int>suff(3);
            suff[0]=1;
            for(int i=m-1;~i;--i)
            {
                int v=G[u][i];
                sz-=len[v];
//                cerr<<"!! "<<v<<' '<<sz<<' '<<sz2<<endl;
                vector<int>sum(sz+sz2+3);
                for(int x=0;x<=sz;++x)
                    for(int y=0;y<=sz2;++y)
                        sum[x+y]=(sum[x+y]+1LL*pref[i][x]*suff[y])%mod;
                int res=0;
                for(int x=0;x<=sz+sz2;++x)
                    for(int y=0;y<=len[v];++y)
                    {
                        int k=1LL*sum[x]*dp[v][y]%mod*y%mod*inv[x+y]%mod;
                        (dp[u][y+1]+=k)%=mod;
                        (res+=k)%=mod;
                    }
                ans=(ans-1LL*siz[v]*res)%mod;
                vector<int>aux(sz2+len[v]+2);
                for(int x=0;x<=len[v];++x)
                    for(int y=0;y<=sz2;++y)
                        aux[x+y]=(aux[x+y]+1LL*dp[v][x]*suff[y])%mod;
                swap(aux,suff);
                sz2+=len[v];
            }
        }
        (ans+=siz[u]-1)%=mod;
//        cerr<<"!"<<u<<' '<<dp[u].size()<<' '<<len[u]<<endl;
//        int tmp=0;
//        for(int i=0;i<=n;++i)
//            (tmp+=dp[u][i])%=mod;
//        (tmp+=mod)%=mod;
//        assert(tmp==1);
//        cerr<<"~"<<u<<endl;
//        for(int i=1;i<=n;++i)
//            cerr<<dp[u][i]<<" \n"[i==n];
    };
    dfs(dfs,1,0);
    cout<<(ans+mod)%mod<<endl;
//    assert(0);
}
constexpr int get_inv(int a)
{
    int ret=1;
    for(int b=mod-2;b;b>>=1,a=1LL*a*a%mod)
        if(b&1)
            ret=1LL*ret*a%mod;
    return ret;
}
void solve()
{
    int n=5000;
    cin>>n;
    vector<vector<int> >G(n+10);
    vector<vector<int> >dp(n+10);
    for(int i=1,u,v;i<n;++i)
        cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
    int ans=0;
    vector<int>len(n+10),siz(n+10);
    auto dfs=[&](auto&&self,int u,int fa)->void
    {
//        cerr<<"~"<<u<<endl;
        {
            auto it=find(all(G[u]),fa);
            if(it!=G[u].end())
                G[u].erase(it);
        }
        len[u]=siz[u]=1;
        if(G[u].empty())
            dp[u].resize(3),dp[u][1]=1;
        else
        {
            int sz=0;
            vector<int>sum(3);
            sum[0]=1;
            for(int v:G[u])
            {
                self(self,v,u),dmax(len[u],len[v]+1),siz[u]+=siz[v];
                vector<int>tmp(sz+len[v]+3);
//                cerr<<v<<' '<<dp[v].size()<<' '<<len[v]<<endl;
                for(int x=0;x<=sz;++x)
                    for(int y=0;y<=len[v];++y)
                    {
//                        cerr<<"doin "<<v<<' '<<y<<' '<<len[v]<<endl;
                        tmp[x+y]=(tmp[x+y]+1LL*sum[x]*dp[v][y])%mod;
                    }
                sz+=len[v];
                swap(tmp,sum);
            }
//            cerr<<"!! "<<u<<endl;
//            for(int i=0;i<=sz;++i)
//                cerr<<sum[i]<<" \n"[i==sz];
            dp[u].resize(len[u]+3);
            for(int v:G[u])
            {
                int l=sz-len[v],s=0;
                for(int i=0;i<=len[v];++i)
                    if(dp[v][i])
                        s=i;
                int K=get_inv(dp[v][s]);
                vector<int>rl(l+3);
                for(int i=l;~i;--i)
                {
                    int&d=rl[i]=1LL*sum[i+s]*K%mod;
                    for(int j=0;j<=s;++j)
                        sum[i+j]=(sum[i+j]-1LL*d*dp[v][j])%mod;
                }
//                cerr<<"!! "<<u<<" -> "<<v<<endl;
//                for(int i=0;i<=l;++i)
//                    cerr<<rl[i]<<" \n"[i==l];
//                for(auto x:sum)
//                    assert(x==0);
                int res=0;
                for(int i=0;i<=len[v];++i)
                    for(int j=0;j<=l;++j)
                    {
                        int d=1LL*dp[v][i]*rl[j]%mod;
                        (sum[i+j]+=d)%=mod;
                        int k=1LL*d*i%mod*inv[i+j]%mod;
                        (dp[u][i+1]+=k)%=mod;
                        (res+=k)%=mod;
                    }
                ans=(ans-1LL*res*siz[v])%mod;
            }
        }
        (ans+=siz[u]-1)%=mod;
//        cerr<<"~"<<u<<endl;
//        for(int i=1;i<=len[u];++i)
//            cerr<<dp[u][i]<<" \n"[i==len[u]];
    };
    dfs(dfs,1,0);
    cout<<(ans+mod)%mod<<endl;
//    assert(0);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    inv[1]=1;
    for(int i=2;i<=N;++i)
        inv[i]=1LL*(mod-mod/i)*inv[mod%i]%mod;
    int c=0,t=5;
    cin>>c>>t;
    while(t--)
        solve();
    return 0;
}
