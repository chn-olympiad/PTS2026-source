#include <bits/stdc++.h>
using namespace std;

int n=3e4,p[30000+10];
mt19937 rnd(time(0));
int main(){
    freopen("perm.in","w",stdout);
    int T=10;
    cout<<"0 "<<T<<'\n';
    while(T--){
        cout<<n<<'\n';
        for(int i=0;i<n;i++) p[i]=i;
        shuffle(p,p+n,rnd);
        for(int i=0;i<n;i++) cout<<p[i]<<' '; cout<<'\n';
    }
}