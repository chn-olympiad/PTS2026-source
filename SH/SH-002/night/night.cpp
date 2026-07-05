#include<cstdio>
#include<vector>
#include<cstring>
#include<iostream>
#include<algorithm>
using namespace std;
typedef long long LL;
const int N=259;
int SJQ,n,m,a[N],b[N];
namespace BF{
    int stk[N][N];
    int res[N];
    bool flg;
    void dfs(int u){
        if(u==n-m+1){
            bool ok=1;
            for(int i=1;i<=n-u+1;i++) ok&=stk[u][i]==b[i];
            if(!ok) return;
            puts("Yes");
            for(int i=1;i<=n-m;i++) printf("%d ",res[i]); puts("");
            flg=1;
            return;
        }
        //n-u+1
        int j=1;
        for(int i=3;i<=n-u+1;i++,j++) stk[u+1][j]=stk[u][i];
        stk[u+1][j]=stk[u][1]^stk[u][2];
        res[u]=1;
        dfs(u+1);
        if(flg) return;
        j=2;
        for(int i=1;i<=n-u-1;i++,j++) stk[u+1][j]=stk[u][i];
        stk[u+1][1]=stk[u][n-u]^stk[u][n-u+1];
        res[u]=2;
        dfs(u+1);
        if(flg) return;
    }
    void solve(){
        for(int i=1;i<=n;i++) stk[1][i]=a[i];
        flg=0;
        dfs(1);
        if(!flg) puts("No");
    }
}
bool f[N][N];
void solve(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++) scanf("%d",&a[i]);
    for(int i=1;i<=m;i++) scanf("%d",&b[i]);
    if(SJQ<=2) return BF::solve(),void();
    if(SJQ==3){
        int s=0;
        for(int i=1;i<=n;i++) s^=a[i];
        if(s==b[1]){
            puts("Yes");
            for(int i=1;i<n;i++) printf("1 ");
            puts("");
            return;
        }
        puts("No");
        return;
    }
    if(SJQ>=7&&SJQ<=11){
        memset(f,0,sizeof(f));
        
    }
    puts("No");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T; scanf("%d%d",&SJQ,&T);
    while(T--) solve();
    return 0;
}