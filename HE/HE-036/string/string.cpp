#include<bits/stdc++.h>
using namespace std;
using llt=long long;
const llt N=210,M=3010;
llt T,n,k,id,dp[M],to[N];char s[N],t[N];
struct sub1
{
    llt check(llt x,llt L)
    {
        llt res=0,D=0;
        for(int i=L;i>=1;i--) t[i]=(x&1)+'0',x>>=1;
        for(int i=1;i<=L;i++)
            for(int j=1;j<=n&&i+j-1<=L;j++)
            {
                if(s[j]>t[i+j-1]) {res+=L-i-j+2;break;}
                if(s[j]<t[i+j-1]) break;
                if(j==n) D=1;else ++res;
            }
        return res*D;
    }
    void solve()
    {
        scanf("%lld%lld",&n,&k);scanf("%s",s+1);
        for(int l=n;l<=15;l++) for(int v=0;v<(1<<l);v++) 
            if(check(v,l)==k) {for(int i=1;i<=l;i++) printf("%c",t[i]);puts("");return;}
        puts("Impossible");
    }   
}s1;
// struct sub2
// {
//     void solve()
//     {
//         scanf("%lld%lld",&n,&k);scanf("%s",s+1);
//         memset(dp,0x3f,sizeof(dp));dp[0]=0;
//         for(int i=0;i+n-1<=k;i++) dp[i+k]=min(dp[i+k],dp[i]+1);
//         for(int i=1;i*(i-1)/2<=k;i++) for(int j=0;j+i*(i-1)/2<=k;j++)
//             dp[j+i*(i-1)/2]=min(dp[j+i*(i-1)/2],dp[j]+j+1);
//         if(dp[k]>=1000000000) {puts("Impossible");return;}
//         printf("%lld\n",dp[k]);
//     } 
// }s2;
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%lld%lld",&id,&T);
    while(T--)
    {
        if(id<=3) s1.solve();

    }
    return 0;
}