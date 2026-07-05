#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int CCFILOVEYOU,int t){

}
int id[505][505],bs[30],tot,dudu[75];
bitset<75>fr[30],fri;
bool add(int i,int x){
    fri.reset();
    fri[i]=1;
    for(int j=tot-1;~j;j--)if(x>>j&1){
        if(!bs[j]){bs[j]=x,fr[j]=fri;return 0;}
        fri^=fr[j],x^=bs[j];
    }
    return 1;
}
bool query(int x){
    fri.reset();
    for(int j=tot-1;~j;j--)if(x>>j&1){
        if(!bs[j])return 0;
        fri^=fr[j],x^=bs[j];
    }
    return 1;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    tot=0;
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)id[i][j]=tot++;
    int hv=0;
    for(int i=0;i<m;i++){
        if(u[i]>v[i])swap(u[i],v[i]);
        hv|=1<<id[u[i]][v[i]];
    }
    for(int i=0;i<=tot;i++)bs[i]=0,fr[i].reset();
    int idt=0;
    for(int i=0;i<(1<<n);i++)if(__builtin_popcount(i)==k){
        int x=0;
        for(int j=0;j<n;j++)if(i>>j&1)
            for(int k=j+1;k<n;k++)if(i>>k&1)x|=1<<id[j+1][k+1];
        dudu[idt]=i;
        //cerr<<"DUDU:"<<idt<<' '<<i<<endl;
        add(idt++,x);
    }
    for(int cc=tot;cc>=0;cc--)for(int i=0;i<(1<<tot);i++)if(__builtin_popcount(i)==cc)
    if(query(i^hv)){
        //cerr<<i<<' '<<hv<<endl;
        report(cc);
        for(int j=0;j<idt;j++)if(fri.test(j)){
            vector<int>ans;
            for(int k=0;k<n;k++)if(dudu[j]>>k&1)ans.push_back(k+1);
            assert(ans.size()==k);
            invert(ans);
        }
        goto END;
    }
    END:;
}
