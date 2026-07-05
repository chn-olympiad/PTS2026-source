#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int len=255;
int c,t,n,m,xa,xb,a[len],b[len];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        xa=xb=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i],xa^=a[i];
        for(int i=1;i<=m;i++) cin>>b[i],xb^=b[i];
        if(xa!=xb) cout<<"No\n";
        else{
            for(int i=1;i<=n-m;i++) cout<<1;
        }
        cout<<'\n';
    }
    return 0;
}
