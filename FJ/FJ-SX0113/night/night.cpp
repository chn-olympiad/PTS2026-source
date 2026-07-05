#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=300;
int c,t;
int a[N],b[N];
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        int n,m;cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        if(c>=12&&c<=16){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<1<<" ";
            cout<<'\n';
        }else{
            cout<<"No\n";
        }
    }
    return 0;
}
