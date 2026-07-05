#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
#define mems(arr,x) memset(arr,x,sizeof(arr))
#define memc(arr1,arr2) memcpy(arr1,arr2,sizeof(arr2))
#define debug(...) fprintf(stderr,__VA_ARGS__)
using namespace std;
const int maxn=510;
int n,m,k;
int G[maxn][maxn];
int p[(1<<18)+10],cnt;
void init(int c, int t) {
    return;
}
vector<vector<int>> vout;
vector<vector<int>> vans;
void out(vector<int> vec,bool flag=true){
    for(int i:vec)for(int j:vec)if(i^j)G[i][j]^=1;
    if(flag)invert(vec);
    else vout.push_back(vec);
}
int deg[maxn];
namespace K3{
    void solve(){
        int ans=0;
        for(int i=1;i<=n;i++){
            if((deg[i]&1)^((n-1)&1))    ans+=n-2;
            else    ans+=n-1;
        }
        ans>>=1;
        report(ans);
        ans=0;
        for(int i=1;i<=n;i++){
            int ls=i;
            while(true){
                int lst=0;bool flag=false;
                for(int j=i+1;j<=n;j++){
                    if(!G[i][j]){
                        if(!lst)    lst=j;
                        else{
                            out({i,lst,j});
                            flag=true;ls=j;
                            break;
                        }
                    }
                }
                if(flag)    continue;
                if(lst&&(lst^n))    out({i,lst,n});
                break;
            }
            int now=count(G[i]+1,G[i]+n+1,1);
            for(int j=i+1;j<=n;j++) ans+=G[i][j];
            if(i^n){
                if((deg[i]&1)^((n-1)&1))    assert(now==n-2);
                else assert(now==n-1);
            }
        }
        vector<int> vec;
        for(int i=1;i<n;i++)if(!G[i][n])vec.push_back(i);
        if(vec.size()&1)    vec.pop_back();
        for(int i=0;i<vec.size();i+=2)  out({vec[i],vec[i+1],n});
        for(int i=2;i<vec.size();i++)   out({vec[0],vec[i-1],vec[i]});
    }
}
int calc(){
    int ans=0;
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(G[i][j])ans++;
    return ans;
}
void starmap(int N, int M, int K, int P, std::vector<int> u,std::vector<int> v) {
    srand(time(0));
    n=N;m=M;k=K;cnt=0;
    mems(deg,0);mems(G,0);vout.clear();vans.clear();
    for(int i=0;i<m;i++){deg[u[i]]++;deg[v[i]]++;G[u[i]][v[i]]=G[v[i]][u[i]]=1;}
    if(k==3)    return K3::solve();
    if(n<=18){
        for(int i=0;i<(1<<n);i++){
            if(__builtin_popcount(i)!=K)    continue;
            p[++cnt]=i;
        }
        int TT=5000,mx=0;
        while(TT--){
            mems(G,0);vout.clear();
            for(int i=0;i<m;i++)    G[u[i]][v[i]]=G[v[i]][u[i]]=1;
            vector<int> v;
            while(true){
                random_shuffle(p+1,p+cnt+1);
                bool flag=false;
                for(int i=1;i<=cnt;i++){
                    v.clear();for(int j=0;j<n;j++)if(p[i]&(1<<j))v.push_back(j+1);
                    int res=0;
                    for(int j:v)for(int k:v)if(j^k)res+=G[j][k];
                    res>>=1;
                    if(res*2<k*(k-1)/2){out(v,0),flag=true;}
                    if(v.size()==P)  break;
                }
                if(!flag)   break;
            }
            int cc=calc();
            if(cc>mx)   mx=cc,vans=vout;
        }
        report(mx);
        for(vector<int> i:vans){
            invert(i);
        }
        return;
    }
}
