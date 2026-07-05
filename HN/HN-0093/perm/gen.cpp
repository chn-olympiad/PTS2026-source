#include<bits/stdc++.h>
#define int long long
#define N 300005
using namespace std;
int n,m,p[N];
mt19937 rnd(random_device{}());
signed main(){
    freopen("perm.in","w",stdout);
    cout<<0<<' '<<10<<"\n";
    for(int i=1;i<=10;i++){
        cout<<1000<<"\n";
        for(int i=1;i<1000;i++) p[i]=i;
        shuffle(p+1,p+1000,rnd);
        cout<<0<<" ";
        for(int i=1;i<1000;i++) cout<<p[i]<<" ";
        cout<<"\n";
    }
}