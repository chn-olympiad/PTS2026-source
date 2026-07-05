#include <bits/stdc++.h>
using namespace std;
const long long mod=998244353;
int T,n,x,y;
vector<int> v[5005];
long long dp[5005][5005],ans[5005];
    long long d[5005][5005],tmp[5005],tmp2[5005];
int si[5005],C;
long long ksm(long long a,long long b){
    long long rt=1;
    while(b){
        if(b&1) rt=rt*a%mod;
        a=a*a%mod;
        b/=2;
    }
    return rt;
}
void dfs(int w,int fa){
    si[w]=1;
    long long sum=0; int cnt=0;
    for(int i=0;i<=n;i++) d[w][i]=0;
    d[w][0]=1;
    for(auto p:v[w]) if(p!=fa){
        dfs(p,w); cnt++; ans[w]=(ans[w]+ans[p]+si[p])%mod; si[w]+=si[p];
        for(int i=0;i<=n;i++) tmp[i]=0;
        for(int i=1;i<=n;i++) if(dp[p][i])for(int j=n;j>=i;j--) tmp[j]=(tmp[j]+dp[p][i]*d[w][j-i])%mod;
        for(int i=0;i<=n;i++) d[w][i]=tmp[i];
    }
    for(auto p:v[w]) if(p!=fa){
        long long A=0;
        for(int i=0;i<=n;i++) tmp[i]=d[w][i];
        int maxn=0;
        for(int i=1;i<=n;i++) if(dp[p][i]) maxn=max(maxn,i);
        for(int i=0;i<=n;i++) {bool f=1;
            for(int j=1;j<=maxn&&j+i<=n;j++) if(dp[p][j]){if(f)tmp2[i]=tmp[i+j]*ksm(dp[p][j],mod-2)%mod; f=0;
            tmp[i+j]=(tmp[i+j]-tmp2[i]*dp[p][j]%mod+mod)%mod;C++;
            }}
        tmp2[n]=0;
        for(int i=1;i<=n;i++)if(dp[p][i]){C++;
            long long P=0;
            for(int j=i;j<=n;j++) P=(P+ksm(j,mod-2)*tmp2[j-i]%mod)%mod;
            dp[w][i+1]=(dp[w][i+1]+dp[p][i]*i%mod*P%mod)%mod,A=(A+dp[p][i]*i%mod*P%mod)%mod;
        }
        ans[w]=(ans[w]-A*si[p]%mod+mod)%mod;
    }
    if(!cnt) dp[w][1]=1;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&T,&T);
    while(T--){
            C=0;
        scanf("%d",&n);
        for(int i=1;i<=n;i++) v[i].clear();
        for(int i=1;i<=n;i++) {for(int j=0;j<=n;j++) dp[i][j]=0; ans[i]=0;}
        for(int i=1;i<n;i++){
            scanf("%d%d",&x,&y);
            v[x].push_back(y);
            v[y].push_back(x);
        }
        dfs(1,1);
        printf("%lld\n",ans[1]);
    }
    return 0;
}
