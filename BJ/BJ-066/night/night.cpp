#include<bits/stdc++.h>
using namespace std; 
#define pii pair<int,int>
#define fr first 
#define sc second 
#define mk make_pair
#define pb push_back
const int MAXN=310;
int read(){int x=0,f=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();return x*f;}
int n,m,a[MAXN],b[MAXN];
deque<int>Q;
void slv0(){
    int k=n-m;
    for(int i=0;i<1<<k;i++){
        for(int i=1;i<=n;i++)Q.pb(a[i]);
        for(int j=0;j<n-m;j++){
            int op=i>>j&1;
            if(!op){
                int x=Q.front();Q.pop_front();
                int y=Q.front();Q.pop_front();
                Q.push_back(x^y);
            }
            else{
                int x=Q.back();Q.pop_back();
                int y=Q.back();Q.pop_back();
                Q.push_front(x^y);
            }
        }
        bool fl=1;
        for(int i=1;i<=m;i++)fl&=Q.front()==b[i],Q.pop_front();
        if(fl){
            puts("Yes");
            for(int j=0;j<n-m;j++)printf("%d ",(i>>j&1)+1);puts("");
            return;
        }
    }
    puts("No");
}
bool f[MAXN][MAXN];
int g[MAXN][MAXN],s[MAXN];
void slv1(){
    if(m==1){
        int tmp=0;
        for(int i=1;i<=n;i++)tmp^=a[i];
        if(tmp==b[1]){
            puts("Yes");
            for(int i=1;i<n;i++)printf("1 ");puts("");
        }
        else puts("No");
    }
    else{
        for(int i=1;i<=n;i++)s[i]=s[i-1]^a[i];
        if(n<=3){
            puts("Yes");
            return;
        }
        for(int i=4;i<=n;i++)if(a[i]!=b[i]){
            for(int j=1;j<=i;j++)f[j][j]=1;
            break;
        }
        for(int i=3;i<=n;i++)for(int j=3;j<=i;j++)if(f[i][j]){
            for(int o=i+4;o<=n;o+=3)if((s[o]^s[i])==b[j+1])f[o][j+1]=1,g[o][j+1]=i;
        }
        if(f[n][m])puts("Yes"),puts("");
        else puts("No");
    }
}
void slv(){
    n=read(),m=read();
    for(int i=1;i<=n;i++)a[i]=read();
    for(int i=1;i<=m;i++)b[i]=read();
    if(n<=16)slv0();
    else slv1();
}
signed main(){
    freopen("night.in","r",stdin);freopen("night.out","w",stdout);
    int __=read(),_=read();while(_--)
    slv();
    cerr<<clock()*1.0/CLOCKS_PER_SEC<<"s\n";

    return 0;
}