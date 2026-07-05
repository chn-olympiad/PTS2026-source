#include "starmap.h"
#include <bits/stdc++.h>
#define F(i,l,r) for(int i=(l);i<=(r);i++)
#define DF(i,l,r) for(int i=(l);i>=(r);i--)
#define SZ(x) (int)x.size()-1
#define all(x) x.begin(),x.end()
#define ms(x,y) memset(x,y,sizeof(x))
#define pb push_back
using namespace std;
typedef long long LL;
typedef unsigned long long ull;
typedef pair<int,int> pii;
template<typename T> void chkmin(T &x,T y){ x=min(x,y);}
template<typename T> void chkmax(T &x,T y){ x=max(x,y);}
template<typename T> void read(T &x){
    x=0;int r=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar()) if(ch=='-') r=-1;
    for(;isdigit(ch);ch=getchar()) x=(x<<1)+(x<<3)+ch-48;
    x*=r;
}
const int N=510;
bool e[N][N],xs[N];
int ban[N];
void xg(vector<int> pos){
    F(i,0,SZ(pos)) F(j,i+1,SZ(pos)) e[pos[i]][pos[j]]^=1,e[pos[j]][pos[i]]^=1;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    F(i,1,n) F(j,1,n) e[i][j]=0;
    F(i,0,m-1) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    if(k==3){
        vector<int> od;
        F(i,1,n){
            xs[i]=(n-1)&1;
            F(j,1,n) if(e[i][j]) xs[i]^=1;
            if(xs[i]) od.pb(i);
        }
        F(i,1,n) ban[i]=0;
        for(int i=0;i<od.size();i+=2) ban[od[i+1]]=od[i];
        vector<vector<int> > cz;
        DF(i,n,1){
            vector<int> sq;
            int las=0;
            F(j,1,i-1) if((!e[i][j])^(j==ban[i])){
                if(las){
                    xg({las,j,i}),cz.pb({las,j,i});
                    las=0;
                }
                else las=j;
            }
        }
        int ans=0;
        F(i,1,n) F(j,i+1,n) ans+=e[i][j];
        report(ans);
        F(i,0,SZ(cz)) invert(cz[i]);
    }
}
void init(int c,int t){

}
