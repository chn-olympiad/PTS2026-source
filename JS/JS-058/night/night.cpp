#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=505,Mod=998244353;
int a[N],b[N];
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    int c,T;cin>>c>>T;
    while(T--){
        int n,m;cin>>n>>m;
        if(c==3){
            int tot=0;
            for(int i=1;i<=n;i++)
                tot^=a[i];
            if(tot!=b[1])cout<<"No"<<'\n';
            else{
                cout<<"Yes"<<'\n';
                for(int i=1;i<n;i++)cout<<1<<' ';
                cout<<'\n';
            }
            continue;
        }
    }
    return 0;
}
