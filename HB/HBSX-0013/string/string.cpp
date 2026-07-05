#include<bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
    int p=0;char ch=getchar();
    while(ch<'0'||ch>'9') ch=getchar();
    while(ch>='0'&&ch<='9') p=(p<<1)+(p<<3)+ch-'0',ch=getchar();
    return p;
}
const int N=205;
int cid,T;
int n,K;
char s[N];
namespace solveA{
    int len;
    bool flag=0;
    char a[N];
    int nxt[N];
    bool hv(){
        int nw=0;
        for(int i=1;i<=len;i++){
            while(nw>0&&s[nw+1]!=a[i]) nw=nxt[nw];
            if(s[nw+1]==a[i]) nw++;
            if(nw==n) return 1;
        }
        return 0;
    }
    char b[N];
    int tot;
    bool check(){ 
        for(int i=1;i<=min(n,tot);i++){
            if(s[i]!=b[i]) return b[i]<s[i];
        } 
        if(tot>=n) return 0;
        return 1;
    }
    void dfs(int x){
        if(x==len+1){
            if(!hv()) return;
            int cnt=0;
            for(int i=1;i<=len;i++){
                for(int j=i;j<=len;j++){
                    tot=0;
                    for(int k=i;k<=j;k++) b[++tot]=a[k];
                    if(check()) cnt++;
                }
            }
            if(cnt==K){
                flag=1;
                for(int i=1;i<=len;i++) putchar(a[i]);putchar('\n');
            }
            return;
        }
        a[x]='0';
        dfs(x+1);
        if(flag) return;
        a[x]='1';
        dfs(x+1);
    }
    void solve(){
        nxt[0]=0;
        nxt[1]=0;
        for(int i=2,j=0;i<=n;i++){
            while(j>0&&s[i]!=s[j+1]) j=nxt[j];
            if(s[i]==s[j+1]) j++;
            nxt[i]=j;
        }
        flag=0;
        for(len=n;len<=15;len++){
            dfs(1);
            if(flag) return;
        }
        puts("Impossible");
    }
}
namespace solveB{
    int get(int x,int y){
        y=min(y,x+1);
        return (2*x-y+2)*(y-1)/2;
    } 
    int f[2005][2];
    pair<int,int> g[2005][2];
    int v[2005],w[2005];
    void dfs(int x,int y){
        int v=g[x][y].first;
        while(v--) putchar('0');
        int fr=x-w[g[x][y].first];
        if(fr==0) return; 
        putchar('1');
        dfs(fr,g[x][y].second); 
    }
    void solve(){
        if(n==1&&K>0){
            puts("Impossible"); 
            return;
        }
        if(get(n,n)>K){
            puts("Impossible");
            return;
        }
        if(get(n,n)==K){
            printf("%s\n",s+1);
            return;
        } 
        for(int i=1;i<=2000;i++){
            v[i]=i+1;
            w[i]=get(i,n);
        }
        memset(f,0x3f,sizeof f);
        f[0][0]=-1;
        for(int i=1;i<=2000;i++){
            int op=0;
            if(i>=n) op=1;
            for(int j=w[i];j<=K;j++){
                if(f[j][0|op]>(f[j-w[i]][0]+v[i])){
                    f[j][0|op]=f[j-w[i]][0]+v[i];
                    g[j][0|op]={i,0};
                } 
                if(f[j][1]>f[j-w[i]][1]+v[i]){
                    f[j][1]=f[j-w[i]][1]+v[i];
                    g[j][1]={i,1};
                } 
            }
        }
        if(f[K][1]<=5000){
            dfs(K,1);putchar('\n');
        }
        else puts("Impossible");
    }
}
namespace solveC{

    void solve(){

    }
}
int main(){ 
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cid=read(),T=read();
    while(T--){
        n=read(),K=read();
        scanf("%s",s+1);
        n=strlen(s+1);
        if(cid>=1&&cid<=3){
            solveA::solve();
            continue;
        }
        if(cid>=4&&cid<=6){
            solveB::solve();
            continue;
        }
        if(cid>=7&&cid<=9){
            solveC::solve();
            continue;
        }
    }
    return 0;
}  