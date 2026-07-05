#include <bits/stdc++.h>

#define int long long

using namespace std;

#define fileio(x,y) freopen(x,"r",stdin),freopen(y,"w",stdout)
#define tup tuple<int,int,int>
#define fir(x) (get<0>(x))
#define sec(x) (get<1>(x))
#define thr(x) (get<2>(x))
#define pii pair<int,int>
#define pb emplace_back
#define i12 __int128_t
#define mt make_tuple
#define mp make_pair
#define LL long long

const int   mod=998244353;
const int   maxn=200+10;

string  s,t,tar;
int     tid,n,k;

bool check()
{
    if(t.find(s)==string::npos) return false;
    int res=0;
    for(int i=0; i<t.size(); i++)
        for(int j=1; i+j<=t.size(); j++)
            res+=(t.substr(i,j)<s);
    return (res==k);
}

void dfs()
{
    if(check()) tar=(!tar.size()||t.size()<tar.size()? t:tar);
    if(t.size()>=15) return;
    t+='0'; dfs(); t.pop_back();
    t+='1'; dfs(); t.pop_back();
    return;
}

void work()
{
    /* Code */
    cin>>n>>k>>s; tar="";
    dfs(); cout<<(tar.size()? tar:"Impossible")<<'\n';
    return;
}

signed main()
{
    fileio("string.in","string.out");
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin>>tid>>t;
    while(t--) work();
    return 0;
} // Cellinia Texas.