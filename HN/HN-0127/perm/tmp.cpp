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
const int maxn=1000+10;
int n,a[maxn],p[maxn],t[maxn];
int query(int *a,int l,int r){
    for(int i=0;i<n;i++) t[i]=0;
    for(int i=l;i<=r;i++) t[a[i]]=1;
    int mex=0;
    while(t[mex]) mex++;
    return mex;
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i],p[i]=i-1;
    do{
        bool flg=1;
        for(int i=1;i<=n;i++){
            for(int j=i;j<=n;j++) flg&=(query(a,i,j)==query(p,i,j));
        }
        if(flg){
            for(int i=1;i<=n;i++) cout<<p[i]<<" ";
            cout<<endl;
        }
    }while(next_permutation(p+1,p+n+1));
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=1;
    // cin>>t;
    while(t--) solve();
    return 0;
}