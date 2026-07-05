#include<bits/stdc++.h>
#define ios ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define ll long long
#define db double
#define fi first
#define se second
using namespace std;
const int N=255;
const int mod=1e9+7;
const int inf=0x3f3f3f3f;

int c,T,n,m;
ll a[N],b[N];

void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=m;i++)cin>>b[i];
    ll suma=0,sumb=0;
    for(int i=1;i<=n;i++)suma^=a[i];
    for(int i=1;i<=m;i++)sumb^=b[i];
    if(suma!=sumb){
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++)cout<<"1 ";
    cout<<"\n";

    return;
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios;cin>>c>>T;
    while(T--)solve();
    return 0;
}