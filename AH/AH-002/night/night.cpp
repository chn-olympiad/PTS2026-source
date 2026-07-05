#include<bits/stdc++.h>
#define ll long long
using namespace std;
template<typename T>void in(T &x){
    int f=1;char c=getchar();
    while((c<'0'||c>'9')&&c!='-') c=getchar();
    if(c=='-'){c=getchar();f=-1;}
    for(x=0;c>='0'&&c<='9';c=getchar()) x=x*10+c-'0';
    x*=f;
}
const int N=255;
int cid,T,n,m,a[2*N],b[N],s[2*N];
bool dp[2*N][N];
namespace sub0{
    int c[2*N];
    void wk(){
        int e=1<<(n-m);
        for(int i=0;i<e;++i){
            for(int j=0;j<n;++j) c[j+n]=a[j+1];
            int L=n,R=2*n-1;
            for(int j=0;j<n-m;++j){
                if(i&(1<<j)) c[++R]=c[L]^c[L+1],L+=2;
                else c[--L]=c[R]^c[R-1],R-=2;
            }
            bool ok=1;
            for(int j=L;j<=R;++j) if(c[j]!=b[j-L+1]) ok=0;
            if(ok){
                printf("Yes\n");
                for(int j=0;j<n-m;++j) printf("%d ",i&(1<<j)?1:2);
                printf("\n");
                return;
            }
        }
        printf("No\n");
    }
}
namespace sub2{
    void wk(){
        int x=0;
        for(int i=1;i<=n;++i) x^=a[i];
        if(x!=b[1]) printf("No\n");
        else{
            printf("Yes\n");
            for(int i=1;i<n;++i) printf("1 ");
            printf("\n");
            return;
        }
    }
}
namespace sub1{
    int s[N];
    bool dp[N][N];int from[N][N];
    void wk(){
        if((n-m)%3){printf("No\n");return;}
        int xx=0;
        for(int i=4;i<=n;++i) xx^=a[i];
        for(int i=4;i<=m;++i) xx^=b[i];
        if(xx){printf("No\n");return;}
        for(int i=1;i<=n;++i) s[i]=s[i-1]^a[i];
        int nw=1;while(nw<m&&a[nw]==b[nw]) nw++;nw--;
        dp[nw][nw]=1;
        for(int i=nw+1;i<=n;++i){
            for(int j=nw+1;j<=m;++j){
                dp[i][j]=0;
                for(int k=i-4;k>=nw;k-=3){
                    if(dp[k][j-1]&&((s[i]^s[k])==b[j])){
                        from[i][j]=k,dp[i][j]=1;
                        break;
                    }
                }
            }
        }
        if(!dp[n][m]){printf("No\n");return;}
        printf("Yes\n");
        for(int i=m,j=n;i>nw;i--){
            int l=j-from[j][i];j=from[j][i];
            while(l>4) printf("2 2 1 "),l-=3;
            printf("2 2 ");
        }
        for(int i=1;i<=m-nw;++i) printf("1 ");
        printf("\n");
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    in(cid),in(T);
    while(T--){
        in(n),in(m);
        for(int i=1;i<=n;++i) in(a[i]);
        for(int i=1;i<=m;++i) in(b[i]);
        if(cid<=2||(cid>=4&&cid<=6)){sub0::wk();continue;}
        if(cid==3){sub2::wk();continue;}
        if(cid>=7&&cid<=11){sub1::wk();continue;}
        for(int i=1;i<=n;++i) a[i+n]=a[i];
        for(int i=1;i<=2*n;++i) s[i]=s[i-1]^a[i];
        bool ok=0;
        for(int i=1;i<=n;++i){
            memset(dp[i-1],0,sizeof(dp[i-1]));
            dp[i-1][0]=1;
            for(int j=i;j<=i+n-1;++j) for(int k=1;k<=m;++k){
                dp[j][k]=0;
                for(int l=j-1;l>=i-1;l-=3) if(dp[l][k-1]&&(s[j]^s[l])==b[k]){dp[j][k]=1;break;}
            }
            if(dp[i+n-1][m]){ok=1;break;}
        }
        printf("%s\n",ok?"Yes":"No");
        if(ok){for(int i=1;i<=n-m;++i) printf("1 ");printf("\n");}
    }
    return 0;
}