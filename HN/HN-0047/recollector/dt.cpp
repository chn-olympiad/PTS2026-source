#include <bits/stdc++.h>
using namespace std;
const int N=5005;
int fa[N];
mt19937 rnd(time(0));
int main(){
    freopen("recollector.in","w",stdout);
    int tid=0,T=5;
    cout<<tid<<' '<<T<<'\n';
    while(T--){
        int n=5000;
        cout<<n<<'\n';
        for(int i=2;i<=100;i++) fa[i]=rnd()%(i-1)+1;
        for(int i=101;i<=n;i++) fa[i]=i-rnd()%90-1;
        for(int i=2;i<=n;i++) cout<<i<<' '<<fa[i]<<'\n';
    }
}