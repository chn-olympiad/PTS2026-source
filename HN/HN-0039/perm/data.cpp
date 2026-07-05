#include <bits/stdc++.h>
using namespace std;
#define int long long
int n=30000,c=0,t=10;
int l=5000,r=5000;
int ot[100010];
int a[100010];
signed main(){
    freopen("1.in","w",stdout);
    cout<<c<<' '<<t<<'\n';
    for(int x=0;x<n;x++){
        a[x]=x;
    }
    srand(time(0));
    while(t--){
        cout<<n<<'\n';
        random_shuffle(a,a+n);
        for(int x=0;x<n;x++){
            cout<<a[x]<<' ';
        }
        cout<<'\n';
    }
}