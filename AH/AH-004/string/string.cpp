#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
template<class T>
void in(T &x){
    x=0; int f=1; char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-') f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        x=x*10+c-'0';
        c=getchar();
    }
    x*=f;
}
const int N=210;
int c,t;
char s[N];
int f[2][2010],g[2010];
int n,k;
char my[20];
string ss,mm,ans[20];
void dfs(int u){
    if(u>1){
        int cnt=0;
        bool ok=0;
        my[u]=0;
        // printf("%s\n",my+1);
        for(int i=1;i<u;i++){
            mm.clear();
            for(int j=i;j<u;j++){
                mm.push_back(my[j]);
                cnt+=mm<ss;
                if(mm==ss) ok=1;
            }
        }
        if(cnt==k&&ok){
            ans[u-1].clear();
            for(int i=1;i<u;i++) ans[u-1].push_back(my[i]);
        }
    }
    if(u<=15){
        my[u]='0';
        dfs(u+1);
        my[u]='1';
        dfs(u+1);
    }
}
void work(){
    in(n); in(k);
    scanf("%s",s+1);
    // c=4;
    // printf("%d %d %d\n",n,k,c);
    if(c<=3){
        ss.clear();
        for(int i=1;i<=n;i++)
            ss.push_back(s[i]);
        for(int i=0;i<=15;i++)
            ans[i].clear();
        dfs(1);
        bool ok=0;
        for(int i=1;i<=15;i++){
            if(ans[i].size()){
                cout<<ans[i]<<endl;
                ok=1;
                return;
            }
        }
        if(!ok) printf("Impossible\n");
    }
    if(c>=4&&c<=6){
        memset(f,0x3f,sizeof(f));
        f[0][0]=-1;
        g[0]=0;
        for(int i=1;i<=k;i++){
            g[i]=g[i-1]+min(i,n-1);
            // if(g[i]==1997) printf("(%d)",i);
        }
        for(int i=1;i<=k;i++)
            for(int j=g[i];j<=k;j++){
                f[0][j]=min(f[0][j],f[0][j-g[i]]+i+1);
                f[1][j]=min(f[1][j],f[1][j-g[i]]+i+1);
                if(i>=n){
                    f[1][j]=min(f[1][j],f[0][j-g[i]]+i+1);
                }
            }
        if(f[1][k]>100000){
            printf("Impossible\n");
            return;
        }
        bool tag=0,use=1;
        while(k){
            bool ok=0;
            for(int i=1;i<=k&&g[i]<=k;i++){
                if(f[use][k-g[i]]+i+1==f[use][k]){
                    if(tag) putchar('1');
                    for(int j=1;j<=i;j++) putchar('0');
                    tag=1;
                    ok=1;
                    k-=g[i];
                    break;
                }
            }
            if(ok) continue;
            use=0;
            for(int i=1;i<=k&&g[i]<=k;i++){
                if(f[0][k-g[i]]+i+1==f[1][k]){
                    if(tag) putchar('1');
                    for(int j=1;j<=i;j++) putchar('0');
                    tag=1;
                    ok=1;
                    k-=g[i];
                    break;
                }
            }
            if(!ok){
                printf("ERR\n");
                return;
            }
        }
        putchar('\n');
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    in(c); in(t);
    while(t--) work();
    return 0;
}