#include "starmap.h"
#include<random>
using namespace std;
int _c;
void init(int c, int t) {
    _c=c;
    return;
}
int const N=505;
bool g[N][N];
int a[N][N],edge[N];
vector<int> ret;
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    mt19937 rng(0);
    uniform_int_distribution<int> U(1,n);
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) g[i][j]=0;
    for(int i=0;i<m;i++) g[u[i]][v[i]]=g[v[i]][u[i]]=1;
    int fail=0,last=p;
    edge[0]=m;
    for(int r=1;r<=p;r++) {
        for(int i=1;i<=n;i++) a[r][i]=i;
        for(int i=1;i<=n;i++) swap(a[r][i],a[r][U(rng)]);
        int cnt=0;
        for(int i=1;i<=k;i++)
            for(int j=1;j<=k;j++) if(i!=j) cnt+=g[a[r][i]][a[r][j]];
        cnt/=2;
        if(k*(k-1)/2-cnt>k*(k-1)/4) {
            for(int i=1;i<=k;i++)
                for(int j=1;j<=k;j++) if(i!=j)
                    g[a[r][i]][a[r][j]]^=1;
            edge[r]=edge[r-1]+k*(k-1)/2-2*cnt;
        } else {
            r--,fail++;
            if(fail>=1000) {
                last=r;
                break;
            }
        }
    }
    int ans=0;
    for(int i=1;i<=last;i++) ans=max(ans,edge[i]);
    report(ans);
    ret.resize(k);
    for(int i=1;i<=last;i++) {
        for(int j=1;j<=k;j++) ret[j-1]=a[i][j];
        invert(ret);
        if(edge[i]==ans) break;
    }
}
