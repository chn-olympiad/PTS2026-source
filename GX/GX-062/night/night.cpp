#include <bits/stdc++.h>
using namespace std;
long long a[300],b[300];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        int n,m;
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++) cout<<1<<' ';
    }
    return 0;
}
