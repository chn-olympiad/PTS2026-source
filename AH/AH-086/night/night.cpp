#include<bits/stdc++.h>
using namespace std;
int C,T,n,m,a[255],b[255];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>C>>T;
    while(T--){
        cin>>n>>m;
        int sum=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            sum=sum^a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(m==1){
            if(sum==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<n;i++){
                    cout<<1<<" ";
                }
                cout<<endl;
            }else{
                cout<<"No\n";
            }
        }else{
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++){
                cout<<1<<" ";
            }
            cout<<endl;
        }
    }
    return 0;
}
