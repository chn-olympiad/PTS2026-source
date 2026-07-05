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
int n,f[num],inv[num],ans[num],lp[num];
vector<int>v[num];
int qpow(int tmp,int x){
    int ans=1;
    while(x){
        if(x&1)ans=(ans*tmp)%mod;
        x>>=1;tmp=(tmp*tmp)%mod;
    }
    return ans;
}
void dfs(int x,int fa){
   
    int sum=0;
    lp[x]=1;
    bool son=0;
    for(int g:v[x])if(g!=fa){
        dfs(g,x);
        add(sum,lp[g]);
        son=1;
    }
    
    for(int g:v[x])if(g!=fa){
        f[g]=lp[g]*qpow(sum,mod-2)%mod;
    }
    if(son){
        lp[x]=0;
        for(int g:v[x])if(g!=fa)add(lp[x],f[g]*(lp[g]+1));
    }
}
void geta(int x,int fa,int sum){
    ans[x]=sum;
    for(int g:v[x])if(g!=fa){
        geta(g,x,(sum+1-f[g])%mod);
    }
}
int C;
void solve(){
    cin>>n;
    F(i,1,n)v[i].clear(),f[i]=ans[i]=lp[i]=0;
    F(i,2,n){
        int x,y;
        cin>>x>>y;
        v[x].pb(y);
        v[y].pb(x);
    }
    dfs(1,0);
    // cout<<'&'<<endl;
    geta(1,0,0);
    int sum=0;
    F(i,1,n)add(sum,ans[i]);
    cout<<(sum+mod)%mod<<'\n';
}
signed main(){
    // freopen("recollector.in","r",stdin);
    // freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int T;
    inv[0]=inv[1]=1;
    F(i,2,num-1)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
    cin>>C>>T;
    while(T--)solve();
}