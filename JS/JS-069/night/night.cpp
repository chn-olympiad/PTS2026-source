#include<bits/stdc++.h>
#define int long long
#define mid (l+r>>1)
#define ls (p<<1)
#define rs (p<<1|1)
using namespace std;
const int N=255;
int C;
int n,m;
int a[N];
int b[N];

void work(){
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(C<=11){
        int ans=0;
        for(int i=m+1;i<=n;i++) ans^=a[i];
        if(ans) cout<<"No\n";
        else cout<<"Yes\n\n";
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T;
    cin>>C>>T;
    while(T--) work();
    return 0;
}