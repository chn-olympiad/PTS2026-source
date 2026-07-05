#include <bits/stdc++.h>
using namespace std;
int n,m,a[500],ans,c,t;
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    if(c!=3){
        while(t--){
                ans=0;
            cin>>n>>m;
        if (n!=m) ans=1;
            for(int i=1;i<=n;i++){
                cin>>a[i];
            }
            for(int i=0;i<m;i++){
                cin>>a[i];
                if(a[i]!=a[i+1]) ans=1;
            }
            if(ans){
                cout<<"No\n";
            }else{
                cout<<"Yes\n";
                cout<<"\n";
            }
        }
    }else{
        while(t--){

        cin>>n>>m;
        ans=0;
        for(int i=1;i<=n;i++){
            cin>>a[1];
            ans^=a[1];
        }
        cin>>a[1];
        if(a[1]==ans){
            cout<<"Yes\n";
            for(int i=1;i<n;i++) cout<<"1 ";
            cout<<"\n";
        }else{
            cout<<"No\n";
        }
        }
    }
    return 0;
}
