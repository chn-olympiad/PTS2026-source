#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
int tid;
void init(int c,int t){tid=c;}
int n,k,p,d[N],G[N][N];

void read(int _n,int m,int _k,int _p,
vector<int> u,vector<int> v){
    n=_n,k=_k,p=_p;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) G[i][j]=0;
    for(int i=0;i<m;i++){
        G[u[i]][v[i]]=G[v[i]][u[i]]=1;
    }
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(i!=j) G[i][j] ^= 1;
}

namespace sub1{
    typedef bitset<160> bit;
    int num,Gid[N][N];

    vector<bit> H;
    vector<int> Hs;
    int hid[2000+5];
    bit preS[2000+5];
    mt19937 rnd('g'+'s'+'w');
    void sol(){
        num=0;
        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) Gid[i][j]=Gid[j][i]=(num++);
        H.clear(); Hs.clear();
        for(int s=0;s<(1<<n);s++) if(__builtin_popcount(s)==k){
            bit res=0;
            for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++){
                if((s>>(i-1)&1) && (s>>(j-1)&1)){
                    res[Gid[i][j]]=1;
                }
            }
            H.push_back(res);
            Hs.push_back(s);
        }
        bit res=0;
        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(G[i][j]) res[Gid[i][j]]=1;
        preS[0]=0;
        for(int i=1;i<=2000;i++){
            hid[i]=rnd()%H.size();
            preS[i]=(preS[i-1]^H[hid[i]]);
        }
        int ans=n*(n-1)/2,gl,gr;
        for(int i=1;i<=2000;i++) for(int j=i;j>=1;j--) if((i-j+1)<=p){
            if((preS[i]^preS[j-1]^res).count()<ans){
                ans=(preS[i]^preS[j-1]^res).count();
                gl=j,gr=i;
            }
        }
        report(n*(n-1)/2-ans);
        for(int i=gl;i<=gr;i++){
            vector<int> tmp;
            for(int j=0;j<n;j++) if(Hs[hid[i]]>>j&1) tmp.push_back(j+1);
            invert(tmp);
        }
    }
}
namespace sub2{
    int d[N];
    void upd(int x,int y,int z){
        d[x]-=G[x][y]+G[x][z],d[y]-=G[y][x]+G[y][z],d[z]-=G[z][x]+G[z][y];
        G[x][y]^=1,G[x][z]^=1,G[y][x]^=1,G[y][z]^=1,G[z][x]^=1,G[z][y]^=1;
        d[x]+=G[x][y]+G[x][z],d[y]+=G[y][x]+G[y][z],d[z]+=G[z][x]+G[z][y];
        vector<int> tmp;
        tmp.push_back(x),tmp.push_back(y),tmp.push_back(z);
        invert(tmp);
    }
    void sol(){
        int ans=0;
        for(int i=1;i<=n;i++){
            d[i]=0;
            for(int j=1;j<=n;j++) d[i]+=G[i][j];
            ans+=(d[i]&1);
        }
        report(n*(n-1)/2-ans/2);
        while(1){
            int fl=0;
            for(int i=1;i<=n;i++) if(d[i]>=2){
                fl=1;
                int lst=-1;
                for(int j=1;j<=n;j++) if(i!=j && G[i][j]){
                    if(lst==-1) lst=j;
                    else upd(i,lst,j),lst=-1;
                }
            }
            if(fl==0) break;
        }
        
    }
}
namespace sub3{
    int d[N];
    void sol(){
        int ans=0,cnt=0;
        for(int i=1;i<=n;i++){
            d[i]=0;
            for(int j=1;j<=n;j++) d[i]+=G[i][j];
            ans+=(d[i]&1);
            cnt+=d[i];
        }
        cnt/=2;
        if(k&1) report(n*(n-1)/2-ans/2);
        else report(n*(n-1)/2-(cnt%2==1 && (k*(k-1)/2)%2==0));
    }
}
void starmap(int n, int m, int k, int p,
vector<int> u,vector<int> v){
    read(n,m,k,p,u,v);
    if(1<=tid && tid<=4) sub1::sol();
    else if(k==3) sub2::sol();
    else sub3::sol();
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static