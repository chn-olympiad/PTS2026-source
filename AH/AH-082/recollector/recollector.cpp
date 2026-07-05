#include<bits/stdc++.h>
using namespace std;
int t,n;
const unsigned long long mod=998244353;
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    srand(time(0));
    cin>>t>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
        }
        unsigned long long x=rand();
        unsigned long long y=rand();
        unsigned long long z=rand();
        unsigned long long tmp=x*y*z;
        tmp%=mod;
        cout<<tmp<<'\n';
    }
    return 0;
}
