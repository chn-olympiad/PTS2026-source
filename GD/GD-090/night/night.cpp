#include<bits/stdc++.h>
using namespace std;
const int N=250;
int n,m,a[N+5],b[N+5];
int pr[N+5],su[N+5],f[N+5][N+5][2];
void tmain(){
    int va=0,vb=0;
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i],va^=a[i];
    for(int i=1;i<=n;i++)cin>>b[i],vb^=a[i];
    cout<<(va==vb?"Yes\n":"No\n");
    if(va==vb){
        for(int i=1;i<=n-m;i++)cout<<"1 ";
        cout<<'\n';
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // double clc=clock();
    int c,t;
    cin>>c>>t;
    while(t--)tmain();
    // cerr<<(clock()-clc)/CLOCKS_PER_SEC;
}