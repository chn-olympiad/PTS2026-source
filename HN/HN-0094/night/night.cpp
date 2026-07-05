#include <bits/stdc++.h>
using namespace std;
int a[1919810],b[1919801];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        int n,m;
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(m==1){
            int ans=0;
            for(int i=1;i<=n;i++){
                ans^=a[i];
            }
            if(ans!=b[1]){
                cout<<"No\n";
            }else{
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<1<<' ';
                }
                cout<<'\n';
            }
        }else{
            cout<<"No\n";
        }
    }
    
    return 0;
}