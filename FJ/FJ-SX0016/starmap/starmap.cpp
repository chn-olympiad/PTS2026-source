#include <bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define pb push_back
#define fi first
#define se second
#define vi vector<int>
#define debug(...) fprintf(stderr,__VA_ARGS__)
using namespace std;
const int inf=0x3f3f3f3f,N=505;
const ll INF=0x3f3f3f3f3f3f3f3f;
int C;
void init(int c,int t){ C=c; }
bitset<N> e[N];
void _invert(vector<int> v){
    for(int x:v) for(int y:v)
        if(x!=y) e[x][y]=!e[x][y];
    invert(v);
}
void starmap(int n,int m,int k,int p,vi u,vi v){
    int S=n*(n-1)>>1;
    // debug("N = %d, S = %d, K = %d\n",n,S,k);
    for(int i=1;i<=n;i++) e[i].reset();
    for(int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    int t=k*(k-1)>>1,ans=0;
    if(k&1^1){
        ans=S;
        if((t&1^1)&&(ans&1)!=(m&1)) ans--;
    }else{
        int w[2];
        w[n-1&1]=n-1,w[n-1&1^1]=n-2;
        int cnt=0;
        for(int i=1;i<=n;i++){
            ans+=w[e[i].count()&1];
            if(e[i].count()&1) cnt++;
        }
        // debug("= %d\n",cnt);
        ans>>=1;
        if((t&1^1)&&(ans&1)!=(m&1))
            ans--;
        if(cnt==n&&(n&1^1)&&m<ans&&k>3&&(t&1^1)&&(C&1)) ans-=2;
    }
    // debug("%d\n",ans);
    report(ans);
    if(k==3){
        for(int i=1;i<=n;i++){
            vector<int> v;
            for(int j=1;j<=n;j++) if(i!=j&&!e[i][j]) v.pb(j);
            while(v.size()>1){
                int x=v.back(); v.pop_back();
                int y=v.back(); v.pop_back();
                _invert({i,x,y});
            }
        }
    }
}