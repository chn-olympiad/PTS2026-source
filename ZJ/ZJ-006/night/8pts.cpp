#include<bits/stdc++.h>
using namespace std;
inline int read(){
    int w=0;char ch=getchar();
    while(!isdigit(ch)) ch=getchar();
    while(isdigit(ch)) w=w*10+ch-'0',ch=getchar();
    return w;
}
const int N=255;
int t,n,m;
int a[N],b[N];
int mp[N*3];
void solve(){
    int fa=0,fb=0;
    for(int i=1;i<=n;i++) fa^=a[i];
    for(int i=1;i<=m;i++) fb^=b[i];
    if(fa!=fb){
        puts("No");
        return;
    }
    if(m==1){
        puts("Yes");
        for(int i=1;i<n;i++) printf("%d ",1);
        return;
    }
    for(int i=0;i<(1<<(n-m));i++){
        int ql=n+1,qr=n*2;
        for(int j=ql;j<=qr;j++){
            mp[j]=a[j-n];
        }
        for(int j=0;j<(n-m);j++){
            if((i>>j)&1){
                qr-=2;
                mp[--ql]=mp[qr+1]^mp[qr+2];
            }else{
                ql+=2;
                mp[++qr]=mp[ql-1]^mp[ql-2];
            }
        }
        int flag=1;
        for(int j=1;j<=m&&flag;j++) flag&=(b[j]==mp[ql+j-1]);
        if(flag){
            puts("Yes");
            for(int j=0;j<(n-m);j++){
                int val=((i>>j)&1)+1;
                printf("%d ",val);
            }
            puts("");
            return;
        }
    }
    puts("No");
}
main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    read();t=read();
    while(t--){
        n=read();m=read();
        for(int i=1;i<=n;i++){
            a[i]=read();
        }
        for(int i=1;i<=m;i++){
            b[i]=read();
        }
        solve();
    }
}