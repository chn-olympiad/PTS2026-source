#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
inline ll read(){
    ll f=1,x=0;char ch=getchar_unlocked();
    while(ch<'0' || ch>'9'){
        if(ch=='-') f=-1;
        ch=getchar_unlocked();
    }
    while(ch>='0' && ch<='9') x=(x<<1)+(x<<3)+(ch^48),ch=getchar_unlocked();
    return x*f;
}
void write(ll x){
    if(x<0) putchar_unlocked('-'),x=-x;
    if(x>9) write(x/10);
    putchar_unlocked(48+x%10);
}
ll c,T,n,m,a[1005],b[1005],x[1005],op[1005],flag;
void dfs(ll len,ll dep){
    if(flag) return;
    if(len==m){
        for(ll i=1;i<=m;i++) if(x[i]!=b[i]) return;
        flag=1;
        puts("Yes");
        for(ll i=1;i<=n-m;i++) write(op[i]),putchar_unlocked(' ');
        putchar_unlocked(10);
        return;
    }
    if(len<m) return;
    ll tmp,X[1005];
    for(ll i=1;i<=len;i++) X[i]=x[i];
    op[dep]=1;
    tmp=x[1]^x[2];
    for(ll i=1;i<=len-2;i++) x[i]=x[i+2];x[len-1]=tmp;
    dfs(len-1,dep+1);

    for(ll i=1;i<=len;i++) x[i]=X[i];
    op[dep]=2;
    tmp=x[len-1]^x[len];
    for(ll i=len-1;i>=2;i--) x[i]=x[i-1];x[1]=tmp;
    dfs(len-1,dep+1);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    c=read(),T=read();
    if(c<=2 || c>4){
        for(;T--;){
            n=read(),m=read();
            flag=0;
            for(ll i=1;i<=n;i++) a[i]=read(),x[i]=a[i],op[i]=0;
            for(ll i=1;i<=m;i++) b[i]=read();
            dfs(n,1);
            if(!flag) puts("No");
        }
        return 0;
    }
    if(c==3){
        for(;T--;){
            n=read(),m=read();
            flag=0;
            for(ll i=1;i<=n;i++) a[i]=read(),flag^=a[i];
            for(ll i=1;i<=m;i++) b[i]=read();
            if(flag==b[1]){
                puts("Yes");
                for(ll i=1;i<n;i++) putchar_unlocked(49),putchar_unlocked(' ');putchar_unlocked(10);
            }
            else puts("No");
        }
        return 0;
    }
    return 0;
}
