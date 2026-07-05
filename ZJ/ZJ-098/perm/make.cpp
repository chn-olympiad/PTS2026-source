#include<bits/stdc++.h>
#define IOS cin.tie(0),cout.tie(0),ios::sync_with_stdio(0)
#define ll long long
#define db double
#define PII pair<int,int>
#define PLL pair<ll,ll>
#define pb push_pack
#define eb emplace_back
#define MS(x,y) memset(x,y,sizeof(x))
#define MC(x,y) memcpy(x,y,sizeof(x))
#define lb(x) ((x)&(-(x)))
using namespace std;
const int N=1e5+20,M=1e5+20;
const ll INF=1e18,mod=998244353;
namespace H_H{
    int n,a[N];
    bool usd[N];
    int main(){
        n=100;
        cout<<11<<" "<<1<<"\n";
        cout<<n<<"\n";
        int cnt=0;
        for(int i=n-1;i;i--){
            int tp=rand()%2;
            if(i==1) usd[a[++cnt]=i]=1;
        }
        int tk=0;
        for(int i=cnt+1;i<=n;i++){
            while(usd[tk]) tk++;
            a[i]=tk++;
        }
        for(int i=1;i<=n;i++) cout<<a[i]<<" ";
        return 0; 
    }
}
int main(){
    // freopen("1.in","r",stdin);
    freopen("perm.in","w",stdout);
    srand(time(0));
    IOS;H_H::main();
    return 0;
}
//run(){ g++ $1.cpp -o $1 -std=c++14 -O2 -std=c++14 -Wall -Wextra -Wshadow -Wconversion && ./$1;}
//check(){ /usr/bin/time -f "%Us %MKB" ./$1;}
//-fsanitize=address,undefined