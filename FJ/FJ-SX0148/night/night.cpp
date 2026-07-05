#include<bits/stdc++.h>
using namespace std;
const int Siz=1<<18;char buf[Siz],*p1=buf,*p2=buf;
#define getchar() p1==p2&&(p2=(p1=buf)+fread(buf,1,Siz,stdin),p1==p2)?EOF:*p1++
int read(){
    int a=0;char ch=getchar();
    while(ch<'0'||ch>'9') ch=getchar();
    while(ch>='0'&&ch<='9') a=a*10+ch-'0',ch=getchar();
    return a;
}
const int N=260;
int n,a[N],m,b[N];deque<int>q;
void solve(){
    n=read(),m=read();for(int i=1;i<=n;i++) a[i]=read();
    for(int i=1;i<=m;i++) b[i]=read();
    if(m==1){
        int s=0;for(int i=1;i<=n;i++) s^=a[i];
        if(s!=b[1]) return printf("No\n"),void();
        printf("Yes\n");for(int i=1;i<n;i++) printf("1 ");printf("\n");
        return;
    }for(int _=0;_<(1<<n-m);_++){
        int s=_;for(int i=1;i<=n;i++) q.push_back(a[i]);
        for(int i=1,u,v;i<=n-m;i++,s>>=1) if(s&1){
            u=q.back(),q.pop_back(),v=q.back(),q.pop_back();q.push_front(u^v);
        }else{
            u=q.front(),q.pop_front(),v=q.front(),q.pop_front();q.push_back(u^v);
        }
        int flag=1;for(int i=1;i<=m;i++,q.pop_front()) if(b[i]!=q.front()) flag=0;
        if(flag){
            printf("Yes\n");for(int i=1;i<=n-m;i++,_>>=1) printf("%d ",1+(_&1));printf("\n");
            return;
        }
    }printf("No\n");
}
signed main(){
    freopen("night.in","r",stdin);freopen("night.out","w",stdout);
    int c=read(),T=read();while(T--) solve();return 0;
}