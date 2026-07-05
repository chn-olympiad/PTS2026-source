#include<bits/stdc++.h>
#define re register
#define ll long long
using namespace std;
inline ll read(){
    ll sum=0,f=1; char c=getchar();
    for(;c<'0'||'9'<c;c=getchar()) if(c=='-') f=-f;
    for(;'0'<=c&&c<='9';c=getchar()) sum=(sum<<1)+(sum<<3)+c-'0';
    return sum*f;
}
/*-----------------*/
const int N=210;
int c,T,n,k; char s[N];
namespace sub1{
    int ans; char t[20];
    inline int check(re int L,re int R){
        int Ix=1,Iy=L;
        while(Ix<=n&&Iy<=R){
            if(s[Ix]<t[Iy]) return 1;
            if(s[Ix]>t[Iy]) return -1;
            Ix++,Iy++;
        }
        if(Ix>n&&Iy>R) return 0;
        return Ix>n?1:-1;
    }
    inline bool solve(re int m){
        for(re int i=0;i<(1<<m);i++){
            for(re int j=1;j<=m;j++)
                t[j]=((i>>(j-1))&1)+'0';
            bool F=0;
            for(re int j=1;j<=m-n+1;j++)
                if(check(j,j+n-1)==0) F=1;
            if(!F) continue;
            int cnt=0;
            for(re int L=1;L<=m;L++)
            for(re int R=L;R<=m;R++)
                if(check(L,R)==-1) cnt++;
            if(cnt==k) return ans=m,true;
        }
        return false;
    }
    inline void mian(){
        while(T--){
            n=read();k=read();
            scanf("%s",s+1); ans=0;
            for(re int i=1;i<=15;i++)
                if(solve(i)) break;
            if(!ans) printf("Impossible\n");
            else{
                for(re int i=1;i<=ans;i++) putchar(t[i]);
                putchar('\n');
            }
        }
    }
}
namespace sub2{
    int dp[3010],to[3010][2];
    inline void mian(){
        while(T--){
            n=read();k=read();scanf("%s",s+1); k-=n-1+n*(n-1)/2;
            if(k<0){printf("Impossible\n");continue;}
            // printf("%d\n",k);
            for(re int i=k;~i;i--) dp[i]=0x3f3f3f3f;
            dp[k]=n; to[k][0]=n;
            for(re int i=k-n+1;i>=0;i-=n-1){
                dp[i]=dp[i+n-1]+1; to[i][0]=dp[i];
            }
            for(re int i=k;i;i--){
                for(re int j=1;;j++){
                    int w;
                    if(j<n) w=j*(j+1)/2;
                    else w=(j-n+1)*(n-1)+n*(n-1)/2;
                    if(w>i) break;
                    dp[i-w]=min(dp[i-w],dp[i]+j+1);
                    if(dp[i-w]==dp[i]+j+1)
                        to[i-w][0]=j,to[i-w][1]=w;
                }
            }
            // for(re int i=0;i<=k;i++) printf("%d %d %d\n",i,dp[i],to[i][1]);
            int now=0;
            while(now<k){
                for(re int i=1;i<=to[now][0];i++) putchar('0');
                if(!to[now][1]) break; now+=to[now][1]; putchar('1');
            }
            putchar('\n');
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    c=read();T=read();
    if(c<=3) sub1::mian();
    else if(c<=6) sub2::mian();
    return 0;
}