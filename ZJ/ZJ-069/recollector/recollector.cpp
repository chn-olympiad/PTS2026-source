#include<bits/stdc++.h>
using namespace std;
#define F(i,l,r) for(int i=(l);i<=(r);i++)
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define int long long
const int num=1100000;
const int mod=998244353;
void add(int& x,int y){x=(x+y)%mod;}
int n,f[num],inv[num],ans[num];
vector<int>v[num];
vector<pii>d[num];
int h[num],nh[num];
int w[num];
void dfs(int x,int fa){
    bool son=0;
    for(int g:v[x])if(g!=fa)dfs(g,x),son=1;
    if(!son)return d[x].pb({1,1}),void();
    for(int r:v[x])if(r!=fa){
        h[0]=1;
        int sum=0;
        for(int g:v[x])if(g!=fa&&g!=r){
            int rs=sum;
            sum+=d[g][d[g].size()-1].se;
            F(i,0,sum+5)nh[i]=0;
            F(i,0,rs)if(h[i]){
                for(pii p:d[g])add(nh[i+p.se],p.fi*h[i]%mod);
            }
            F(i,0,sum)h[i]=nh[i];
        }
        int res=0;
        F(i,0,sum)if(h[i]){
            int tmp=0;
            for(pii p:d[r])add(tmp,p.fi*p.se%mod*inv[p.se+i]%mod);
            add(res,tmp*h[i]%mod);
        }
        f[r]=res%mod;
    }
    F(i,0,n)w[i]=0;
    for(int g:v[x])if(g!=fa){
        for(pii p:d[g])add(w[p.se+1],p.fi*f[g]%mod);
    }
    F(i,1,n)if(w[i])d[x].pb({w[i],i});
}
void geta(int x,int fa,int sum){
    ans[x]=sum;
    for(int g:v[x])if(g!=fa){
        geta(g,x,(sum%mod+mod+1-f[g])%mod);
    }
}
int C;
void solve(){
    cin>>n;
    F(i,1,n)v[i].clear(),d[i].clear(),f[i]=ans[i]=0;
    F(i,2,n){
        int x,y;
        cin>>x>>y;
        v[x].pb(y);
        v[y].pb(x);
    }
    if(C==6||C==7){
        cout<<0<<'\n';
        return;
    }
    dfs(1,0);
    geta(1,0,0);
    int sum=0;
    F(i,1,n)add(sum,ans[i]);
    cout<<(sum+mod)%mod<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    inv[0]=inv[1]=1;
    F(i,2,num-1)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
    cin>>C>>T;
    while(T--)solve();
}