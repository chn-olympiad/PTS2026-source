#include <bits/stdc++.h>
using namespace std;
int u[100005],v[100005];
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    cin>>c;
    int n;
    cin>>n;
    for(int i=1;i<=n-1;i++){
        cin>>u[i]>>v[i];
    }
    int m;
    cin>>m;
    while(m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        cout<<(s+t)%r<<endl;
    }
    return 0;
}
