#include <bits/stdc++.h>
using namespace std;
const int N=255;
long long n,m,suma,sumb;
long long a[N],b[N];


int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        suma=0;
        sumb=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            suma=suma^a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
            sumb=sumb^b[i];
        }
        if(suma!=sumb){
            cout<<"No"<<"\n";
            continue;
        }
        cout<<"Yes"<<"\n";
        for(int i=1;i<=n-m;i++){
            cout<<1<<" ";
        }
        cout<<"\n";
    }
    return 0;
}
