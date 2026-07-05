#include <bits/stdc++.h>
#define CO const
#define PB push_back
using namespace std;
using CI=CO int;
using LL=long long;using CL=CO LL;
constexpr int N=5000+5;
#define FOR(i,l,r) for(int i=(l);i<=(r);++i)
#define FER(i,r,l) for(int i=(r);i>=(l);--i)
int n,m;
int a[N],b[N];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while(T--){
        cin>>n>>m;
        FOR(i,1,n)cin>>a[i],a[i]^=a[i-1];
        FOR(i,1,m)cin>>b[i],b[i]^=b[i-1];
        if(a[n]==b[m]){
            cout<<"Yes\n";
            FOR(i,1,n-m)cout<<"1 ";
            cout<<'\n';
        }else cout<<"No\n";
    }
    return 0;
}