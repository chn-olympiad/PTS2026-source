#include<bits/stdc++.h>
using namespace std;
const int N=5005,P=998244353;
typedef long long i64;
vector<int> f[N];
int n,l[N],r[N];
i64 ans,dp[N][N],siz[N],val[N],tmp[N],inv[N];
i64 qpow(i64 a,int b=P-2){
    i64 res=1;
    while(b) {
        if(b&1) res=(res*a)%P;
        a=(a*a)%P;
        b>>=1;
    }
    return res;
}
void dfs(int x,int y){
    siz[x]=1;
    for(int u:f[x]) {
        if(u==y) continue;
        dfs(u,x); siz[x]+=siz[u];
    }
    if(siz[x]==1) {
        l[x]=r[x]=1; dp[x][1]=1;
        return;
    }
    // sort(f[x].begin(),f[x].end(),[&](int a,int b){return siz[a]*(r[b]-l[b]+1)<siz[b]*(r[a]-l[a]+1);});
    for(int i=0;i<=siz[x];++i) val[i]=0; val[0]=1;
    int nowl=0,nowr=0;
    for(int u:f[x]) {
        if(u==y) continue;
        for(int i=nowr;i>=nowl;--i) {
            if(val[i]==0) continue;
            for(int j=l[u];j<=r[u];++j) {
                val[i+j]=(val[i+j]+dp[u][j]*val[i])%P;
            }
            val[i]=0;
        }
        nowl+=l[u]; nowr+=r[u];
    }

    // for(int i=nowl;i<=nowr;++i) printf("x=%d val[%d]=%lld\n",x,i,val[i]);

    l[x]=1e9; r[x]=-1e9;
    for(int u:f[x]) {
        for(int i=nowl-l[u];i<=nowr;++i) tmp[i]=val[i];
        int num=qpow(dp[u][l[u]]);
        for(int i=nowl;i<=nowr;++i) {
            if(tmp[i]==0) continue;
            tmp[i-l[u]]=(tmp[i]*num)%P;
            for(int j=r[u]-l[u];j>=0;--j) tmp[i+j]=((tmp[i+j]-tmp[i-l[u]]*dp[u][j+l[u]])%P+P)%P;
            assert(tmp[i]==0);
        }
        // for(int i=nowl-l[u];i<=nowr;++i) printf("x=%d u=%d tmp[%d]=%lld\n",x,u,i,tmp[i]);
        for(int j=l[u];j<=r[u];++j) {
            if(dp[u][j]==0) continue;
            for(int k=nowl-l[u];k<=nowr-r[u];++k) {
                i64 p=(inv[j+k]*j)%P; i64 p2=(dp[u][j]*tmp[k])%P;
                ans=(ans+(((p2*siz[u])%P)*(P+1-p)))%P; dp[x][j+1]=(dp[x][j+1]+p*p2)%P;
                l[x]=min(l[x],j+1); r[x]=max(r[x],j+1);
                // printf("x=%d u=%d j=%d k=%d tmp=%lld ans+=%lld\n",x,u,j,k,tmp[k],(((p2*siz[u])%P)*(P+1-p))%P);
            }
        }
    }
    // printf("l[%d]=%d r[%d]=%d\n",x,l[x],x,r[x]);
    // for(int i=l[x];i<=r[x];++i) printf("dp[%d][%d]=%lld\n",x,i,dp[x][i]);
    // printf("\n\n");
}
void init(){
    inv[1]=1;
    for(int i=2;i<N;++i) {
        inv[i]=(1ll*(P-P/i)*inv[P%i])%P;
        // if(i<=5) printf("inv[%d]=%lld\n",i,inv[i]);
    }
}   
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int id,T; cin>>id>>T; init();
    while(T--) {
        cin>>n;
        for(int x,y,i=1;i<n;++i) {
            cin>>x>>y;
            f[x].push_back(y);
            f[y].push_back(x);
        }
        ans=0; 
        dfs(1,0);
        cout<<ans<<'\n';

        for(int i=0;i<=n;++i) f[i].clear();
        for(int i=0;i<=n;++i) for(int j=0;j<=n;++j) dp[i][j]=0;
        for(int i=0;i<=n;++i) val[i]=tmp[i]=l[i]=r[i]=siz[i]=0;
    }
	return 0;
}