#include<bits/stdc++.h>
#define int long long
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
#define mid ((l+r)>>1)
#define lowbit(x) ((x)&-(x))
#define pii pair<int,int> 

using namespace std;
const int N=2e5+5,mod=998244353;

int p[N];
signed main(){
    freopen("1.in","w",stdout);
        srand(time(0));
    cout<<0<<' '<<100<<'\n';
    int T=100;
    while(T--) {
        int n=5;
        p[0]=4,p[1]=2,p[2]=0,p[3]=1,p[4]=3;
        // int n=3e2;
        // for(int i=0;i<n;i++) p[i]=i;
        // random_shuffle(p,p+n);
        cout<<n<<"\n";
        for(int i=0;i<n;i++) cout<<p[i]<<' ';cout<<'\n';
    }
    return 0;
}
