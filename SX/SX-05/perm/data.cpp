#include<bits/stdc++.h>
using namespace std;
int a[34000],n;
signed main(){
    cout<<0<<' '<<1<<'\n';
    n=3000;
    cout<<n<<'\n';
    for(int i=1;i<=n;i++){
        a[i]=i-1;
    }
    // for(int i=1;i<=n;i++)
    for(int i=1;i<=n;i++){
        cout<<a[i]<<' ';
    }
    return 0;
}