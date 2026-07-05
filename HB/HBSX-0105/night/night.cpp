#include<bits/stdc++.h>
using namespace std;
const int N = 25 + 10;
int T,n,m,a[N],b[N],c[N * 4],head=1,tail=1,st[N],top,flag;
bool same(){for(int i=1;i<=m;++i) if(c[i+head-1]!=b[i]) return false;return true;}
void dfs(int now){
    if(now>n-m){
        if(same()) flag=1;
        return ;
    }
    c[--head]=c[tail--]^c[tail--],st[++top]=2;dfs(now+1);
    if(flag) return ;
    tail+=2,head++,--top;
    c[++tail]=c[head++]^c[head++],st[++top]=1;dfs(now+1);
    if(flag) return ;
    tail--,head-=2,--top;
}
signed main(){
    ios::sync_with_stdio(false),cin.tie(0);
    freopen("night.in","r",stdin),freopen("night.out","w",stdout);
    cin>>T>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;++i) cin>>a[i];
        for(int i=1;i<=m;++i) cin>>b[i];
        for(int i=1;i<=n;++i) c[i+n]=a[i];
        head=n+1,tail=2*n,top=0,flag=0;
        dfs(1);
        cout<<(flag?"Yes\n":"No\n");
        if(flag) for(int i=1;i<=top;++i) cout<<st[i]<<' ';
        cout<<'\n';
    }
    return 0;
}