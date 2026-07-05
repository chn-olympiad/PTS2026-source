#include<bits/stdc++.h>
using namespace std;
int C,T,n,m,a[255],b[255],ax,bx;
void work() {
    cin>>n>>m;
    ax=bx=0;
    for(int i=1;i<=n;i++) cin>>a[i],ax^=a[i];
    for(int i=1;i<=m;i++) cin>>b[i],bx^=b[i];
    if(ax==bx) {
        cout<<"Yes\n";
        for(int i=n-m;i;i--) cout<<"2 ";
        cout<<'\n';
    }
    else cout<<"No\n";
}
int main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>C>>T;
    while(T--) {
        work();
    }
    return 0;
}