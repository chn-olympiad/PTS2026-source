#include<bits/stdc++.h>
#include "starmap.h"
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
const int maxn=500+10;
int o,n,m,k,p;
bitset<maxn> g[maxn];
void init(int c,int t){
    o=c;
}
namespace Solve1{
    const int maxs=(1<<18)+10;
    vector<vector<int> > vec;
    int p[maxs];
    void solve(){
        vector<vector<int> > res;
        int sum=m;
        vec.clear();
        for(int i=1;i<(1<<n);i++){
            p[i]=p[i>>1]+(i&1);
            if(p[i]==k){
                vector<int> tmp;
                for(int j=1;j<=n;j++) if((i>>(j-1))&1) tmp.pb(j);
                vec.pb(tmp);
            }
        }
        // for(auto p:vec){
        //     for(int x:p) cout<<x<<" ";
        //     cout<<endl;
        // }
        while(1){
            bool flg=0;
            for(auto p:vec){
                int s=0;
                for(int i=0;i<k;i++){
                    for(int j=i+1;j<k;j++) s+=g[p[i]][p[j]];
                }
                if(s<k*(k-1)/2-s){
                    // cout<<"do:"<<endl;
                    // for(int x:p) cout<<x<<" ";
                    // cout<<endl<<s<<endl;
                    res.pb(p),flg=1;
                    for(int i=0;i<k;i++){
                        for(int j=i+1;j<k;j++) g[p[i]][p[j]]=(g[p[i]][p[j]]^1);
                    }
                    sum-=s,sum+=k*(k-1)/2-s;
                }
            }
            if(!flg) break;
        }
        report(sum);
        for(int i=1;i<=n;i++,cout<<endl){
            for(int j=1;j<=n;j++) cout<<g[i][j];
        }
        for(auto p:res) invert(p);
    }
}
namespace Solve2{
    void rev(int x,int y){
        g[x][y]=(g[x][y]^1),g[y][x]=(g[y][x]^1);
    }
    void solve(){
        for(int i=1;i<=n;i++){
            g[i][i]=1;
            for(int j=1;j<i;j++) g[i][j]=g[j][i];
        }
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++) g[i][j]=(g[i][j]^1);
        }
        vector<vector<int> > res;
        int sum=m;
        while(1){
            bool flg=0;
            for(int i=1;i<=n;i++){
                for(int j=i+1;j<=n;j++){
                    bitset<maxn> f=(g[i]&g[j]);
                    if(f.count()){
                        int x=f._Find_first();
                        if(!g[i][j]) sum-=2;
                        sum+=3,rev(i,j),rev(i,x),rev(j,x),flg=1;
                        res.pb({i,j,x});
                    }
                }
            }
            // cerr<<sum<<endl;
            if(!flg) break;
        }
        report(sum);
        for(auto p:res) invert(p);
    }
}
void starmap(int N,int M,int K,int P,vector<int> u,vector<int> v){
    n=N,m=M,k=K,p=P;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) g[i][j]=0;
    for(int i=0;i<m;i++) g[u[i]][v[i]]=1;
    if(o<=4) Solve1::solve();
    else if(5<=o&&o<=7) Solve2::solve();
}
/*
010110011111111111
000110111111110011
000111111111101111
000011111110111110
000001111111001111
000000111011111101
000000011111101011
000000001110111111
000000000110101101
000000000011101111
000000000001111110
000000000000111011
000000000000011101
000000000000001110
000000000000000111
000000000000000011
000000000000000001
000000000000000000
*/