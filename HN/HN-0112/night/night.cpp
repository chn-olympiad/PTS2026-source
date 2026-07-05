#include <bits/stdc++.h>
using namespace std;
const int N=2e5+5;

int c,t,n,a[N],b[N],m,q[N],tt;

void dfs(int dep,int l,int r){
    if(dep==n-m){
        for(int i=1;i<=m;i++){
            if(a[i+l-1]!=b[i]) return ;
        }
        tt=1;
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++) cout<<q[i]<<" ";
        cout<<"\n";
        return ;
    }
    int x=a[l-1];
    a[l-1]=(a[r]^a[r-1]);
    q[dep+1]=2;
    dfs(dep+1,l-1,r-2);
    if(tt) return ;
    a[l-1]=x;

    int y=a[r+1];
    a[r+1]=(a[l]^a[l+1]);
    q[dep+1]=1;
    dfs(dep+1,l+2,r+1);
    if(tt) return ;
    a[r+1]=y;
    return ;
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i+n];
        }
        for(int i=1;i<=m;i++) cin>>b[i];
        tt=0;
        dfs(0,n+1,n*2);
        if(!tt){
            cout<<"No\n";
        }
    }

    return 0;
}
