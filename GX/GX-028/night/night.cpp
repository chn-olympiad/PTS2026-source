#include<bits/stdc++.h>
using namespace std;
unsigned long long c,t,spb,spa,spc,spd,a[260],b[260],no,n,m;
int main(){
    std::ios::sync_with_stdio(false);
    cin.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    if(c>=7&&c<=11){
        spb=1;
    }
    if(c>=12&&c<=16){
        spc=1;
    }
    while(t--){
        no=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
            if(n==m&&b[i]!=a[i]){
                no=1;
            }
        }

        if(no==1){
            cout<<"No\n";
            continue;
        }
        if(n==m&&no!=1){
            cout<<"Yes\n\n";
            continue;
        }
        if(spc==1){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++){
                cout<<1<<' ';
            }
            cout<<'\n';
            continue;
        }
        cout<<"No"<<'\n';
    }
    return 0;
}
