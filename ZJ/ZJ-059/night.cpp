#include<bits/stdc++.h>
#define fr(i,l,r) for(int i=l;i<=r;i++)
#define gr(i,r,l) for(int i=r;i>=l;i--)
using namespace std;
const int N=310;
inline int read(){
    int x=0;char ch=getchar();bool fg=0;
    while(!isdigit(ch)) fg|=(ch=='-'),ch=getchar();
    while(isdigit(ch)) x=(x<<3)+(x<<1)+ch-'0',ch=getchar();
    return fg?(~(x-1)):x;
}
int C,T,n,m,a[N],b[N],c[N];
int d[N],e[N<<2],as[N];
void ck(){
    int hd=n+1,ed=2*n;
    fr(i,hd,ed) e[i]=a[i-n];
    fr(i,1,n-m){
        if(d[i]==1)
            e[++ed]=e[hd]^e[hd+1],hd+=2;
        else e[--hd]=e[ed]^e[ed-1],ed-=2;
    }
    int flg=1;
    fr(i,hd,ed)
        flg&=(e[i]==b[i-hd+1]);
    if(flg){
        as[0]=1;fr(i,1,n-m) as[i]=d[i];
    }
}
void dfs(int x){
    if(as[0]) return; if(!x){ck();return;}
    d[x]=1,dfs(x-1),d[x]=2,dfs(x-1);
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    C=read(),T=read();
    while(T--){
        n=read(),m=read();
        fr(i,1,n) a[i]=read(),c[i]=c[i-1]^a[i];
        fr(i,1,m) b[i]=read();
        if(m==1){
            if(c[n]!=b[1]){printf("No\n");continue;}
            else{printf("Yes\n");fr(i,1,n-1) printf("2");puts("");}
        }
        else{
            as[0]=0,dfs(n-m);
            if(!as[0]){printf("No\n");continue;}
            printf("Yes\n");
            fr(i,1,n-m) printf("%d ",as[i]);puts("");
        }
    }
    return 0;
}