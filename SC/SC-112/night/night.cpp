#include<bits/stdc++.h>
using namespace std;
#define db(x...) fprintf(stderr,x)
const int N=255;
int T,tid;
int a[N],b[N];
int op[N],ok,n,m;
int c[N];
void dfs(int len){
    if(ok) return ;
    if(len==m){
        // db("???\n");
        bool f=1;
        for(int i=1;i<=m&&f;++i)
            if(c[i]!=b[i]){
                f=0;
            }
        if(f){
            ok=1;
            printf("Yes\n");
            for(int i=1;i<=n-m;++i) printf("%d%c",op[i]," \n"[i==n-m]);
        }
        return ;
    }
    int a=c[1],b=c[2];
    c[len+1]=a^b;
    for(int i=1;i<len;++i) c[i]=c[i+2];
    --len;
    op[n-len]=1;
    dfs(len);
    ++len;
    for(int i=len;i>2;--i) c[i]=c[i-2];
    c[1]=a,c[2]=b;

    a=c[len-1],b=c[len];
    c[0]=a^b;
    for(int i=len-1;i;--i) c[i]=c[i-1];
    --len;
    op[n-len]=2;
    dfs(len);
    ++len;
    for(int i=1;i<len;++i) c[i]=c[i+1];
    c[len-1]=a,c[len]=b;
}
void slv(){
    cin>>n>>m;
    for(int i=1;i<=n;++i) cin>>a[i];
    for(int i=1;i<=m;++i) cin>>b[i];
    if(m==1){
        printf("No\n");
        return ;
    }
    for(int i=1;i<=n;++i) c[i]=a[i];
    ok=0;
    dfs(n);
    if(!ok) printf("No\n");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>tid>>T;
    while(T--) slv();
    fclose(stdin);
    fclose(stdout);
    return 0;
}
//11:52

