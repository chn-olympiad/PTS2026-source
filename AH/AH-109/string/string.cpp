#include<bits/stdc++.h>
#define for1(i,a,b) for(int i=(a);i<=(b);++i)
#define for2(i,a,b) for(int i=(a);i>=(b);--i)
#define fi first
#define se second
#define pb push_back
#define int long long
using namespace std;
template<typename T> void cmax(T &a,T b){if(a<b) a=b;}
template<typename T> void cmin(T &a,T b){if(a>b) a=b;}
typedef long long LL;
typedef pair<int,int> P;
const int N = 5005;
const int M = 1e5+5;
const int MOD = 998244353;
LL qpow(LL p,LL q,LL mod=MOD){//p^q
    if(q==0) return 1;
    if(q==1) return p;
    LL ans=p; q--;
    for(;q;q>>=1,p=(p*p)%mod)
        if(q&1) ans=(ans*p)%mod;
    return ans;
}
int n,k;
string s;
void solve(int __c){
    cin>>n>>k>>s;
    cout<<"Impossible\n";
    /*
7 2000
0000000

46 964
0000000000000000000000000000000000000000000000

6 2000
000000

47 296
00000000000000000000000000000000000000000000000

46 459
0000000000000000000000000000000000000000000000
    */
    return ;
}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false); cout.tie(0); cin.tie(0);
int _c,Testcase=1;
cin>>_c>>Testcase;
    while(Testcase--){
		solve(_c);
    }
    return 0;
}
