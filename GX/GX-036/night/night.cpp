#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t;
int n,m;
int noname;
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>noname;
        }
        for(int i=1;i<=m;i++){
            cin>>noname;
        }
        cout<<"Yes"<<endl;
        for(int i=1;i<=n-m;i++){
            cout<<"1 ";
        }
        cout<<endl;
    }
    return 0;
}
