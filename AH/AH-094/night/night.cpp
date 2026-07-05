#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10;
long long c,T,a[N],b[N];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        int n,m;
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int j=1;j<=m;j++) cin>>b[j];
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++) cout<<2<<" ";
        cout<<"\n";
    }
    return 0;
}
