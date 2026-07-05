#include<bits/stdc++.h>
using namespace std;
const int N=3000;
int n,m;
int a[N],b[N],pq;
int c[N],doo[N];
void dfs(int x,int l,int r){
    if(x==n-m){
        for(int i=1;i<=m;i++) if(b[i]!=c[l+i-1]) return;
        pq=1;
        return;
    }
    doo[x+1]=1;
    int u=c[l],v=c[l+1];
    c[r+1]=u^v;
    dfs(x+1,l+2,r+1);
    c[l]=u,c[l+1]=v;
    if(pq) return;
    doo[x+1]=2;
    u=c[r],v=c[r-1];
    c[l-1]=u^v;
    dfs(x+1,l-1,r-2);
    c[r]=u,c[r-1]=v;
}
void solve(){
    cin>>n>>m;
    int all1=0,all2=0;
    for(int i=1;i<=n;i++) cin>>a[i],all1^=a[i];
    for(int i=1;i<=m;i++) cin>>b[i],all2^=b[i];
    if(all1!=all2) return cout<<"No\n",void();
    if(m==1){
        int all=0;
        for(int i=1;i<=n;i++) all^=a[i];
        cout<<"Yes\n";
        for(int i=1;i<n;i++) cout<<1<<" ";
        cout<<"\n";
        return;
    }
    if(n<=16){
        pq=0;
        int l=1500;
        for(int i=1;i<=n;i++) c[l+i-1]=a[i];
        dfs(0,l,l+n-1);
        if(!pq) cout<<"No\n";
        else{
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<doo[i]<<" ";
            cout<<"\n";
        }
        return ;
    }
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++) cout<<1<<" ";
    cout<<"\n";
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int __,_;
    cin>>__>>_;
    while(_--) solve();
    return 0;
}