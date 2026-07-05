#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,m;
char a[260],b[260],way[260];
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    int all=0,all2=0;
    for(int i=1;i<=n;i++)all^=a[i];
    for(int i=1;i<=m;i++)all2^=b[i];
    if(all==all2){
        cout<<"Yes\n";
        for(int i=1;i<=n;i++)cout<<1<<" ";
        cout<<"\n";
    }else{
        cout<<"No\n";
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--)solve();
    return 0;
}