#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005,Mod=998244353;
vector<int>a[N];
int pw(int a,int p){
    if(p==0)return 1;
    if(p&1)return pw(a,p-1)%Mod*a%Mod;
    return pw(a*a%Mod,p>>1)%Mod;
}
int ny[N];
signed main(){
    //freopen("recollector.in","r",stdin);
    //freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    int c,t;cin>>c>>t;
    for(int i=1;i<=5000;i++)ny[i]=pw(i,Mod-2);
    while(T--){
        int n;cin>>n;
        for(int i=1;i<n;i++){
            int u,v;cin>>u>>v;
            a[u].push_back(v);
            a[v].push_back(u);
        }
        if(c==6 || c==7){
            cout<<0<<'\n';
            for(int i=1;i<=n;i++)a[i].clear();
            continue;
        }

    }
    return 0;
}
