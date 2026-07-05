#include<bits/stdc++.h>
using namespace std;
#define LL long long
const int mod=998244353;
const int N=1505;
int c,T,n,siz[N],mx[N],limp[N],lims[N],p[N][N];
vector<int>e[N],son[N];
LL pre[N][N],suf[N][N],tmp[N];
LL ans;
LL inv[N];
LL qpow(LL a,int b) {
    LL res=1;
    while(b) {
        if(b&1)res=res*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return res;
}
inline void add(int &x,int y) {
    x+=y;
    if(x>mod)x-=mod;
}
void dfs(int x,int f,int d) {
    ans=(ans+d)%mod;siz[x]=mx[x]=1;
    son[x].push_back(0);
    for(auto v:e[x]) {
        if(v==f)continue;
        dfs(v,x,d+1);
        siz[x]+=siz[v];
        son[x].push_back(v);
        mx[x]=max(mx[x],mx[v]+1);
    }
    int l=(int)son[x].size()-1;
    if(!l)p[x][1]=1;
    int sum=0;
    pre[0][0]=1;limp[0]=0;
    for(int i=1;i<=n;i++)pre[0][i]=0;
    for(int i=1;i<=l;i++) {
        int v=son[x][i];
        for(int j=0;j<=sum+mx[v];j++) {
            pre[i][j]=0;
            for(int k=max(j-sum,0);k<=j;k++) {
                if(k>mx[v])break;
                //if(p[v][k]==0)break;
                pre[i][j]=(pre[i][j]+pre[i-1][j-k]*p[v][k])%mod;
            }
            //printf("%lld ",pre[i][j]);
        }
        sum+=mx[v];
        limp[i]=sum;
        //printf("\n");
    }
    sum=0;
    suf[l+1][0]=1;lims[l+1]=0;
    for(int i=1;i<=n;i++)suf[l+1][i]=0;
    for(int i=l;i>=1;i--) {
        int v=son[x][i];
        for(int j=0;j<=sum+mx[v];j++) {
            suf[i][j]=0;
            for(int k=max(j-sum,0);k<=j;k++) {
                if(k>mx[v])break;
                //if(p[v][k]==0)break;
                suf[i][j]=(suf[i][j]+suf[i+1][j-k]*p[v][k])%mod;
            }
        }
        sum+=mx[v];
        lims[i]=sum;
    }
    for(int i=1;i<=l;i++) {
        int v=son[x][i];
        for(int j=0;j<=sum;j++)tmp[j]=0;
        for(int j=0;j<=limp[i-1];j++)
            for(int k=0;k<=lims[i+1];k++)
                tmp[j+k]=(tmp[j+k]+pre[i-1][j]*suf[i+1][k])%mod;
        int s=0;
        for(int j=1;j<=sum;j++) {
            for(int k=1;k<=j;k++) {
                if(k>mx[v])break;
                int prob=tmp[j-k]*p[v][k]%mod*k%mod*inv[j]%mod;
                //cerr<<prob<<'\n';
                add(s,prob);
                add(p[x][k+1],prob);
                //s=(s+prob)%mod;
                //p[x][k+1]=(p[x][k+1]+prob)%mod;
                //ans=(ans-prob*siz[v]%mod+mod)%mod;
            }
        }
        ans=(ans-1ll*siz[v]*s%mod+mod)%mod;
    }
    /*for(int i=1;i<=n;i++)
        printf("%lld ",p[x][i]);
    printf("\n");*/
}
void solve() {
    scanf("%d",&n);ans=0;
    for(int i=1,u,v;i<n;i++) {
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1,0,0);
    //for(int i=1;i<=n;i++)printf("%d ",mx[i]);
    //printf("\n");
    printf("%lld\n",ans);

    for(int i=1;i<=n;i++)son[i].clear(),e[i].clear();
    for(int i=1;i<=n;i++)
        for(int j=0;j<=n;j++)
            p[i][j]=0;
}
int main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&T);
    for(int i=1;i<N;i++)inv[i]=qpow(i,mod-2);
    while(T--)
        solve();

    return 0;
}
