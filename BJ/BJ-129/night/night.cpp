#include<bits/stdc++.h>
#define ll long long
#define count wshnl
using namespace std;
const int M=998244353;
const int N=5005;
int n,m,a[N],b[N],c,T;
void solve(){
    cin>>n>>m;
    int x1=0,x2=0;
    for(int i=1;i<=n;i++)cin>>a[i],x1^=a[i];
    for(int i=1;i<=m;i++)cin>>b[i],x2^=b[i];
    if(x1==x2){
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)cout<<1<<" ";cout<<"\n";
    }
    else cout<<"No\n";
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--)solve();
    return 0;
} 