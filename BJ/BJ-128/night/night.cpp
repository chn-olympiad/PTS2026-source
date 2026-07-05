#include<bits/stdc++.h>
using namespace std;
int n,m,a[255],b[255];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int C,T;
    cin>>C>>T;
    while(T--){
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
            if(ans==b[1]){
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++){
                    cout<<1<<" ";
                }
                cout<<endl;
            }
            else cout<<"No"<<endl;
            continue;
        }
    }
    return 0;
}
