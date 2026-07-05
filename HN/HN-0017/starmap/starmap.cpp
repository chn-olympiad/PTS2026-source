#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define ll long long
#define pii pair<int,int>
#define popc __builtin_popcount
#define lowbit(x) (x&-x)
#define ull unsigned long long
#define All(v) v.begin(),v.end()
#ifdef int
const int inf=1e18;
#else 
const int inf=1e9;
#endif
const int N=505;
int n,k,p;
bitset<N-5+1> b[N+1];
inline int read(){
    int x(0),t(0);
    static char ch=getchar();
    while(!isdigit(ch)) t|=ch=='-',ch=getchar();
    while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
    return t?-x:x;
}
int id[N],val[N],v[N];
void init(int c,int t){}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    for(int i=1;i<=n;i++) b[i].reset();
    for(int i=0;i<m;i++){
        int x=u[i],y=v[i];
        b[x][y]=b[y][x]=1;
    }
    mt19937 rd(time(0));
    int now=m;
    iota(id+1,id+1+n,1);
    vector<vector<int> > VV;
    for(int i=1;i<=p;i++){
        pair<int,vector<int> > tmp;
        tmp.first=-inf;
        tmp.second=vector<int>{};
        int t=50;
        while(t--){
            shuffle(id+1,id+1+n,rd);
            int tot=0,V=0;
            fill(val+1,val+1+n,0);
            for(int i=1;i<=n;i++){
                int x=id[i];
                if(tot==k) break;
                if(val[x]>=0){
                    V+=val[x];
                    v[++tot]=x;
                    for(int j=i+1;j<=n;j++){
                        int y=id[j];
                        if(b[x][y]) val[y]--;
                        else val[y]++;
                    }
                }
            }
            if(tot==k&&V>tmp.first){
                tmp.first=V,tmp.second.clear();
                for(int i=1;i<=tot;i++) tmp.second.emplace_back(v[i]);
            }
        }
        if(tmp.first<0) break;
        now+=tmp.first;
        for(int i=1;i<=k;i++){
            for(int j=i+1;j<=k;j++){
                int x=tmp.second[i-1],y=tmp.second[j-1];
                b[x][y]=b[x][y]?0:1;
                b[y][x]=b[y][x]?0:1;
            }
        }
        VV.emplace_back(tmp.second);
    }
    report(now);
    for(auto &i:VV) invert(i);
}