#include<bits/stdc++.h>
using namespace std;
#define fi first
#define sc second
#define pii pair<int,int>
#define pdd pair<double,double>
#define pb push_back
#define umap unordered_map
#define mset multiset
#define pq priority_queue
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define fixs fixed<<setprecision
#define FileIn(x) freopen(x".in","r",stdin)
#define FileOut(x) freopen(x".out","w",stdout)
#define FileIO(x) FileIn(x),FileOut(x)
const int maxn=250+10;
int o,n,m,a[maxn],b[maxn];
namespace Solve1{
    vector<int> s,t,stk,res;
    map<vector<int>,int> mp;
    bool dfs(vector<int> now){
        if((int)now.size()==m){
            mp[now]=1;
            return 0;
            // if(now==t) return res=stk,1;
            // return 0;
        }
        vector<int> tmp;
        int sz=now.size();
        tmp.pb(now[sz-2]^now[sz-1]),stk.pb(2);
        for(int i=0;i<sz-2;i++) tmp.pb(now[i]);
        if(dfs(tmp)) return 1;
        tmp.clear(),stk.pop_back(),stk.pb(1);
        for(int i=2;i<sz;i++) tmp.pb(now[i]);
        tmp.pb(now[0]^now[1]);
        if(dfs(tmp)) return 1;
        stk.pop_back();
        return 0;
    }
    void solve(){
        s.clear(),t.clear(),stk.clear();
        for(int i=1;i<=n;i++) s.pb(a[i]);
        for(int i=1;i<=m;i++) t.pb(b[i]);
        dfs(s);
        for(auto it:mp){
            for(int x:it.fi){
                for(int i=0;i<n;i++) cout<<((x>>i)&1);
                cout<<" ";
            }
            cout<<endl;
        }
    }
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    Solve1::solve();
    // if(o<=2) Solve1::solve();
    // else if(o==3) Solve2::solve();
}
int main(){
    // FileIO("night");
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=1;
    // cin>>o>>t;
    while(t--) solve();
    return 0;
}