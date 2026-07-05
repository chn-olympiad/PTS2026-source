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
string s,t;
int n,cnt;
void solve(){
    cin>>s>>t,n=s.size();
    for(int i=0;i<n;i++){
        for(int j=i;j<n;j++){
            string str=s.substr(i,j-i+1);
            cnt+=(str<t);
        }
    }
    cout<<cnt<<endl;
}
int main(){
    FileIn("tmp");
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=1;
    // cin>>t;
    while(t--) solve();
    return 0;
}