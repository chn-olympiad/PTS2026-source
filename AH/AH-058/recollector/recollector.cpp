#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
const int N=5050,mod=998244353;
typedef long long ll;
int f[N][N],p[N],q[N],F[N],fac[30000],ifac[30000];
int qpow(int a,int b){
    ll s=1;for(;b;b>>=1,a=(ll)a*a%mod)if(b&1)s=(ll)s*a%mod;return s;
}
int Re(int t){
    return (ll)fac[t-1]*ifac[t]%mod;
}
int n,C,mxde[N],de[N],sz[N];
vector<int>g[N];
void DIV(int*A,int*B,int ra,int rb){
    int lb=0;
    while(B[lb]==0)lb++;
    for(int i=lb;i<=ra;i++){
        A[i-lb]=A[i];
    }
    for(int i=lb+1;i<=rb;i++){
        B[i]=(ll)B[i]*qpow(B[lb],mod-2)%mod;
    }
    for(int i=0;i<=ra-rb;i++){
        A[i]=(ll)A[i]*qpow(B[lb],mod-2)%mod;
    }
    for(int i=0;i<=ra-rb;i++){
        for(int j=1;j+lb<=rb&&j<=i;j++){
            if(B[j+lb]==0||A[i-j]==0)continue;
            A[i]-=(ll)B[j+lb]*A[i-j]%mod;
            if(A[i]<0)A[i]+=mod;
        }
    }
    for(int i=lb+1;i<=rb;i++)B[i]=(ll)B[i]*B[lb]%mod;
}
void dfs(int x,int fa){
    mxde[x]=de[x]=de[fa]+1;
    sz[x]=1;
    if(g[x].size()==1&&x!=1||g[x].size()==0){
        f[x][1]=1;
        return;
    }
    int sum=0;
    for(int i=0;i<g[x].size();i++){
        int v=g[x][i];
        if(v==fa)continue;
        dfs(v,x);
        mxde[x]=max(mxde[x],mxde[v]);
        sum+=mxde[v]-de[v]+1;
        sz[x]+=sz[v];
    }
    p[0]=1,q[0]=0;
    for(int i=1;i<=sum;i++)p[i]=q[i]=0;
    sum=0;
    for(int i=0;i<g[x].size();i++){
        int v=g[x][i];
        if(v==fa)continue;
        sum+=mxde[v]-de[v]+1;
        for(int j=1;j<=sum;j++)q[j]=0;
        for(int j=1;j<=mxde[v]-de[v]+1;j++){
            if(f[v][j]==0)continue;
            for(int i=sum;i>=j;i--){
                if(p[i-j]==0)continue;
                q[i]=((ll)p[i-j]*f[v][j]+q[i])%mod;
            }
        }
        for(int i=0;i<=sum;i++)p[i]=q[i];
    }/*
    cout<<x<<":";
    for(int i=1;i<=n;i++){
        cout<<p[i]<<" ";
    }
    cout<<endl;*/
    for(int i=0;i<g[x].size();i++){
        int v=g[x][i];
        if(v==fa)continue;
        for(int i=0;i<=sum;i++)q[i]=p[i];
        /*for(int j=1;j<=mxde[v];j++){
            for(int i=sum-j;i>=0;i--){
                q[i]+=p[i+j]*(qpow(f[v][j],mod-2));
                q[i]%=mod;
            }
        }*/
        DIV(q,f[v],sum,mxde[v]-de[v]+1);
        /*
        cout<<x<<" "<<v<<":";
        for(int j=1;j<=n;j++)cout<<q[j]<<" ";
        cout<<endl;*/
        for(int j=1;j<=mxde[v]-de[v]+1;j++){
            if(f[v][j]==0)continue;
            for(int i=0;i<=sum-(mxde[v]-de[v]+1);i++){
                if(q[i]==0)continue;
                ll tmp=(ll)f[v][j]*q[i]%mod*j%mod*Re(i+j)%mod;
                f[x][j+1]+=tmp;
                F[v]+=tmp;
                if(f[x][j+1]>=mod)f[x][j+1]-=mod;
                if(F[v]>=mod)F[v]-=mod;
            }
        }
    }
}
void solve(){
    cin>>n;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1,0);
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
           //cout<<f[i][j]<<" ";
           f[i][j]=0;
        }
        //cout<<endl;
    }
   // cout<<endl;
    ll ans=0;
    //for(int i=1;i<=n;i++)cout<<(mod+1-F[i])<<","<<sz[i]<<" ";
    for(int i=2;i<=n;i++)ans+=(ll)sz[i]*(mod+1-F[i]),ans%=mod;//,cout<<"("<<ans<<")";
    for(int i=1;i<=n;i++)F[i]=0,g[i].clear();
    cout<<ans<<endl;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    fac[0]=ifac[0]=1;
    for(int i=1;i<=20000;i++){
        fac[i]=(ll)fac[i-1]*i%mod;
        ifac[i]=qpow(fac[i],mod-2);
    }
    int T;
    cin>>C>>T;
    while(T--){
        solve();
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
