#include <bits/stdc++.h>
#define rep(i,n) for(int i=0,del##i##verme=int(n);i<del##i##verme;++i)
#define rep1(i,n) for(int i=1,parano##i##a=int(n);i<=parano##i##a;++i)
#define per(i,n) for(int i=int(n)-1;i>=0;--i)
#define per1(i,n) for(int i=int(n);i>=1;--i)
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define y0 LingLuo
#define y1 VividCycle
typedef long long ll;
typedef unsigned long long ull;
typedef long double ldb;
const ll mod1=998244353;
const ll mod2=1000000007;
using namespace std;
int ctest,n,q,u,v;
vector<int> P,Q;
vector<int> con[100005];
int s,t,x,y,r;
int f_chain(int ct,int a,int b)
{
    if(a==ct) return (b==ct)?1:2;
    return (b==a)?1:((b==ct)?2:3);
}
void solve1()
{
    int ct=1;
    rep1(i,n) if(int(con[i].size())!=1) ct=i;
    while(q--)
    {
        int ans=0;
        cin>>s>>t>>x>>y>>r;P.clear();Q.clear();
        if(s==t)
        {
            P.pb(s);Q.pb(t);
        }
        else
        {
            if(x==0)
            {
                P.pb(s);
            }
            else
            {
                P.pb(ct);if(s!=ct)P.pb(s);if(t!=ct)P.pb(t);
            }
            if(y==0)
            {
                Q.pb(t);
            }
            else
            {
                Q.pb(ct);if(s!=ct)Q.pb(s);if(t!=ct)Q.pb(t);
            }
        }
        for(int a:P) for(int b:Q)
        {
            if(f_chain(ct,a,b)<=r) ++ans;
        }
        cout<<ans<<'\n';
    }
}
int dep[100005],par[100005];
void dfs(int ver,int p)
{
    par[ver]=p;dep[ver]=dep[p]+1;
    for(int xt:con[ver]) if(xt!=p) dfs(xt,ver);
}
int flag[100005],toki;
void make_path(int a,int b)
{
    if(dep[a]<dep[b]) swap(a,b);
    while(dep[a]>dep[b])
    {
        flag[a]=toki;a=par[a];
    }
    while(a!=b)
    {
        flag[a]=flag[b]=toki;a=par[a];b=par[b];
    }
    flag[a]=toki;
}
int check_path(int a,int b)
{
    int ans=0;
    if(dep[a]<dep[b]) swap(a,b);
    while(dep[a]>dep[b])
    {
        ans+=(flag[a]==toki);a=par[a];
    }
    while(a!=b)
    {
        ans+=(flag[a]==toki)+(flag[b]==toki);
        a=par[a];b=par[b];
    }
    ans+=(flag[a]==toki);
    return ans;
}
void solve2()
{
    dfs(1,0);
    while(q--)
    {
        cin>>s>>t>>x>>y>>r;
        ++toki;
        make_path(s,x?t:s);
        cout<<check_path(t,y?s:t)<<'\n';
    }
}
ll hsh[100005];
vector<int> son[100005];
bool cmp(int a,int b)
{
    if(hsh[a]==hsh[b]) return false;
    rep(i,min(son[a].size(),son[b].size()))
    {
        if(hsh[son[a][i]]!=hsh[son[b][i]]) return cmp(son[a][i],son[b][i]);
    }
    return son[a].size()<son[b].size();
}
bool cmp2(int a,int b)
{
    return cmp(b,a);
}
void sort_son(int ver,int p)
{
  //  cout<<"? "<<ver<<" par = "<<p<<endl;
    hsh[ver]=1;
    son[ver].clear();
    for(int xt:con[ver]) if(xt!=p)
    {
        son[ver].pb(xt);sort_son(xt,ver);
        hsh[ver]=ll(__int128(hsh[xt])*hsh[ver]%1000000007998244353);
    }
    hsh[ver]=ll((__int128(hsh[ver])*706344253614358765+201459614990110678)%1000000007998244353);
    sort(son[ver].begin(),son[ver].end(),cmp2);
//    cout<<ver<<" "<<hsh[ver]<<endl;
  //  cout<<"done "<<ver<<endl;
}
vector<int> al;
void solve5678()
{
    while(q--)
    {
        cin>>s>>t>>x>>y>>r;
      //  cout<<"?q "<<s<<" "<<t<<" "<<r<<endl;
        sort_son(s,0);
        al.clear();
        int cc=1;
   //     cout<<"all done"<<endl;
     //   cout<<"? "<<t<<" "<<r<<endl;
        rep1(i,n)
        {
            if(cmp(t,i))
            {
                ++cc;
         //       cout<<t<<" < "<<i<<endl;
            }
        }
        if(cc<=r) cout<<"1\n";else cout<<"0\n";
    }
}
int main()
{
    #ifndef DEBUG
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    #endif
    ios_base::sync_with_stdio(false);cin.tie(0);cin>>ctest>>n;
    rep1(i,n-1)
    {
        cin>>u>>v;con[u].pb(v);con[v].pb(u);
    }
    cin>>q;
    if(ctest==1)
    {
        solve1();return 0;
    }
    if(ctest==2)
    {
        solve2();return 0;
    }
    if(5<=ctest&&ctest<=8)
    {
        solve5678();return 0;
    }
    return 0;
}
// ikiro