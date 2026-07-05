#include<bits/stdc++.h>
using namespace std;
int c,T;
const int N = 2e3+10;
int a[N];
int b[N];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        int n,m;
        cin>>n>>m;
        for(int i = 1;i<=n;i++)cin>>a[i];
        for(int i = 1;i<=m;i++)cin>>b[i];
        if(m==1){
            int all = 0;
            for(int i = 1;i<=n;i++)all^=a[i];
            if(all==b[1]){
                cout<<"Yes\n";
                for(int i = 1;i<=n-m;i++)cout<<1<<" ";
                cout<<"\n";
            }
            else cout<<"No\n";
        }
        else cout<<"No\n";
    }
    return 0;
}
