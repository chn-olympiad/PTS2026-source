#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[255],b[255];
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    for(int i=0;i<t;i++){
        cin>>n>>m;
        for(int j=0;j<n;j++)
            cin>>a[j];
        for(int j=0;j<m;j++)
            cin>>b[j];
        int A=0,B=0;
        for(int j=0;j<n;j++)
            A^=a[j];
        for(int j=0;j<m;j++)
            B^=b[j];
        if(A==B){
            cout<<"Yes\n";
            for(int j=0;j<n-m;j++)
                cout<<1<<' ';
            cout<<'\n';
        }
        else cout<<"No\n";
    }
    return 0;
}