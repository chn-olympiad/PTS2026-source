#include"perm.h"
#include<bits/stdc++.h>
#define PII pair<int,int>
#define sec second
#define fir first
using namespace std;
const int N=3e4+7;
void init(int c,int t){
    return;
}
vector<int> p;
vector<int> occ;
vector<PII> PR;
int CUR;
inline int Nxt(){
    while(occ[CUR]!=-1)CUR--;
    return CUR;
}
int PQ(int l,int r){
    if(l>r)return 0;
    // cout<<l<<" "<<r<<endl;
    return query(l,r);
}
int PM[N],SM[N];
int f[N];
inline void InitDSU(int n){
    for(int i=0;i<=n;i++)f[i]=i;
}
inline int Find(int x){
    return f[x]==x?x:f[x]=Find(f[x]);
}
inline void Merge(int x,int y){
    x=Find(x),y=Find(y);
    f[x]=y;
}
std::vector<int> perm(int n){
    int l=-1,r=n;
    int NL=0,NR=n-1;
    CUR=n-1;PR.clear();
    p.resize(n);occ.resize(n);
    for(int i=0;i<n;i++)p[i]=occ[i]=-1;
    int La=PQ(NL+1,r-1),Ra=PQ(l+1,NR-1);
    int P0=-1;
    while(l^r){
        if(La>Ra){
            l=NL;p[NL]=La;occ[La]=NL;
            PR.push_back((PII){NL,0});
            int u=NL+1,A=PQ(u+1,r-1);
            while(A==La){
                u++;A=PQ(u+1,r-1);
            }La=A;NL=u;
        }else if(La<Ra){
            r=NR;p[NR]=Ra;occ[Ra]=NR;
            PR.push_back((PII){NR,1});
            int u=NR-1,A=PQ(l+1,u-1);
            while(A==Ra){
                u--;A=PQ(l+1,u-1);
            }Ra=A;NR=u;
        }else{
            assert(NL==NR);
            p[NL]=Ra;occ[Ra]=NR;
            PR.push_back((PII){NL,0});
            PR.push_back((PII){NL,1});
            P0=NL;
            break;
        }
    }
    for(int i=0;i<n;i++){
        if(i==P0){
            for(int j=P0;j<n;j++)PM[i]=0;
            break;
        }
        if(p[i]!=-1)PM[i]=p[i];
        else PM[i]=PM[i-1];
    }
    for(int i=n-1;i>=0;i--){
        if(i==P0){
            for(int j=0;j<=P0;j++)SM[i]=0;
            break;
        }
        if(p[i]!=-1)SM[i]=p[i];
        else SM[i]=SM[i+1];
    }
    InitDSU(n);
    for(int i=0;i<n;i++)if(p[i]!=-1)Merge(i,i+1);
    int pl=P0,pr=P0;
    for(int i=0;i<n;i++){
        if(occ[i]==-1){
            while(pl>0&&PM[pl-1]<i)pl--;
            while(pr<n-1&&SM[pr+1]<i)pr++;
            int t=Find(pl);
            assert(t<=pr);
            p[t]=i;
            Merge(t,t+1);
        }
    }
    return p;
}
