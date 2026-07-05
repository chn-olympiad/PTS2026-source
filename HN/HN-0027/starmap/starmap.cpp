#include "starmap.h"
#include<bits/stdc++.h>
#define pii pair<int,int> 
using namespace std;
const int N=505;

void init(int c,int t) {
    return ;
}
bool ST;
int in[N][N],e[N][N];
int cnt[N];
pii to[N];
int tot;
int st[N],top;
bitset<(1<<28)+1> b,c;
bool ED;
int pct(int x){
    return __builtin_popcount(x);
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    tot=-1;
    for(int i=1;i<=n;i++) {
        for(int j=i+1;j<=n;j++) {
            to[++tot]={i,j};
            e[i][j]=tot;
        }
    }
    int ans=m;
    int x=0;
    for(int i=0;i<m;i++) {
        x|=(1<<e[u[i]][v[i]]);
    }
    b[x]=1;
    for(int S=0;S<(1<<n);S++){
        top=0;
        for(int i=0;i<n;i++) if((S>>i)&1) st[++top]=i+1;
        if(pct(S)==k) {
            int w=0;
            for(int i=1;i<=top;i++) {
                for(int j=i+1;j<=top;j++) {
                    int x=st[i],y=st[j];
                    w|=(1<<e[x][y]);
                }
            } 
            // cerr<<w<<"\n";
            for(int i=b._Find_first();i<=(1<<((n-1)*n/2));i=b._Find_next(i)) {
                c[i^w]=1;
            }
            b|=c;
            c.reset();
        }
    }
    int w=0;
    for(int S=0;S<(1<<(tot+1));S++) {
        if(b[S]) {
            // cerr<<S<<'\n';
            if(pct(S)>ans) ans=pct(S),w=S;
        }
    }
    report(ans);
}

