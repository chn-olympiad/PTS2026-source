#include <bits/stdc++.h>
using namespace std;
const int nn=505;
int n,u[nn],v[nn];

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int tes;
    cin>>tes>>tes;
    while(tes--){
        cin>>n;
        for(int i=1;i<n;i++)cin>>u[i]>>v[i];
        int fl=1;
        for(int i=1;i<n;i++)
            if(u[i]!=i || v[i]!=i+1)fl=0;
        if(fl){
            cout<<0<<'\n';
            continue;
        }
        //dfs()
    }
    return 0;
}
