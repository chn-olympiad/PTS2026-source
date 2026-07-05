#include<bits/stdc++.h>
#define int long long
#define mid (l+r>>1)
#define ls (p<<1)
#define rs (p<<1|1)
using namespace std;
const int N=5100,P=998244353;
vector<int> G[N];
int dp[N][N],dp2[N][N],l2[N],r2[N],l[N],r[N],dp3[N][N],l3[N],r3[N];
int n;
void init(){
    for(int i=0;i<=n;i++) G[i].clear();
    for(int i=0;i<=n;i++){
        for(int j=0;j<=n;j++){
            dp[i][j]=dp2[i][j]=dp3[i][j]=0;
        }
        l[i]=l2[i]=l3[i]=n+10;
        r[i]=r2[i]=r3[i]=0;
    }
}
int inv[100005];
int qmi(int a,int b){
    int ans=1;
    for(;b;b>>=1,a=a*a%P){
        if(b&1) ans=ans*a%P;
    }
    assert(ans>0);
    return ans;
}
int fa[N];
int lf[N];
int ll[N],lr[N];
int lt=0;
int dep[N];
int ldp[N][N];
int siz[N];
void get(int x,int f){
    dep[x]=dep[f]+1;
    fa[x]=f;
    ll[x]=n+1;
    lr[x]=0;
    siz[x]=1;
    for(int i=0;i<G[x].size();i++){
        int y=G[x][i];
        if(y==f) continue;
        get(y,x);
        ll[x]=min(ll[x],ll[y]);
        lr[x]=max(lr[x],lr[y]);
        siz[x]+=siz[y];
    }
    if(x!=1&&G[x].size()==1||G[x].size()==0){
        lf[++lt]=x;
        ll[x]=lr[x]=lt;
        ldp[x][lt]=1;
    }
}
int ed(int x){
    if(G[x].size()==0) return 0;
    return G[x][G[x].size()-1];
}
int w[N];
int ans=0;
void dfs(int x){
    for(int i=0;i<G[x].size();i++){
        int y=G[x][i];
        dfs(y);
        int z;
        if(i==0) z=0;
        else z=G[x][i-1];
        l[y]=n+1;
        r[y]=0;
        for(int j=l[z];j<=r[z];j++){
            for(int k=ll[y];k<=lr[y];k++){
                int a=dep[lf[k]]-dep[y]+1,b=ldp[y][k];
                dp[y][j+a]=(dp[y][j+a]+dp[z][j]*b%P)%P;
                l[y]=min(l[y],j+a);
                r[y]=max(r[y],j+a);
            }
        }
    }
    for(int i=G[x].size()-1;i>=0;i--){
        int y=G[x][i];
        int z;
        if(i==G[x].size()-1) z=0;
        else z=G[x][i+1];
        l2[y]=n+1;
        r2[y]=0;
        for(int j=l2[z];j<=r2[z];j++){
            for(int k=ll[y];k<=lr[y];k++){
                int a=dep[lf[k]]-dep[y]+1,b=ldp[y][k];
                dp2[y][j+a]=(dp2[y][j+a]+dp2[z][j]*b%P)%P;
                l2[y]=min(l2[y],j+a);
                r2[y]=max(r2[y],j+a);
                // cout<<"cjdjlfds"<<y<<' '<<j+a<<' '<<dp2[y][j+a]<<'\n';
        // cout<<"sk;ws"<<y<<':'<<l2[y]<<' '<<r2[y]<<' '<<'\n';
            }
        }
    }
    for(int i=0;i<G[x].size();i++){
        int z,t;
        if(i==G[x].size()-1) z=0;
        else z=G[x][i+1];
        if(i==0) t=0;
        else t=G[x][i-1];
        int y=G[x][i];
        // if(y>5000){
        //     cout<<y<<'\n';
        //     break;
        // }
        l3[y]=n+1;
        r3[y]=0;
        // continue;
        for(int j=l[t];j<=r[t];j++){
            for(int k=l2[z];k<=r2[z];k++){
                dp3[y][j+k]=(dp3[y][j+k]+dp2[z][k]*dp[t][j])%P;
                l3[y]=min(l3[y],j+k);
                r3[y]=max(r3[y],j+k);
            }
        }
        // cout<<y<<':'<<l3[y]<<' '<<r3[y]<<'\n';
    }
    for(int i=G[x].size()-1;i>=0;i--){
        int y=G[x][i];
        w[y]=0;
        int z;
        if(i==0) z=0;
        else z=G[x][i-1];
        for(int j=ll[y];j<=lr[y];j++){
            int a=dep[lf[j]]-dep[y]+1,b=ldp[y][j];
            for(int k=l3[y];k<=r3[y];k++){
                w[y]=(w[y]+a*b%P*dp3[y][k]%P*inv[a+k])%P;
                // cout<<y<<' '<<z<<':'<<a<<' '<<b<<' '<<dp3[y][k]<<' '<<k<<' '<<inv[a+k]<<' '<<w[y]<<'\n';
            }
        }
        // cout<<y<<':'<<w[y]<<'\n';
        ans=(ans+(1+P-w[y])*siz[y])%P;
        for(int j=ll[y];j<=lr[y];j++) ldp[x][j]=ldp[y][j]*w[y]%P;
    }
}
void work(){
    cin>>n;
    init();
    for(int i=1;i<n;i++){
        int a,b;
        cin>>a>>b;
        G[a].push_back(b);
        G[b].push_back(a);
    }
    l[0]=l2[0]=l3[0]=0;
    r[0]=l2[0]=l3[0]=0;
    dp[0][0]=dp2[0][0]=dp3[0][0]=1;
    lt=0;
    get(1,0);
    for(int i=1;i<=n;i++) G[i].clear();
    for(int i=2;i<=n;i++) G[fa[i]].push_back(i);
    ans=0;
    dfs(1);
    cout<<(ans+P)%P<<'\n';
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T;
    cin>>c>>T;
    for(int i=1;i<=100005;i++) inv[i]=qmi(i,P-2);
    // cout<<inv[2]<<'\n';
    while(T--) work();
    return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/