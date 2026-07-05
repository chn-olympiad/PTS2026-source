#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
namespace DYC{

const int N=505,M=160;

int cnt,tot,num,id[N][N],sta[M],rk[M];
bitset<M>val[M],pos[M];
mt19937 Rnd(time(0));
void Init(int c,int t){return ;}
bool Insert(bitset<M>v,bitset<M>p){
    for(int i=tot-1;i>=0;i--)if(v[i]){
        if(!val[i].count()){
            val[i]=v,pos[i]=p;
            return 1;
        }
        v^=val[i],p^=pos[i];
    }
    return 0;
}
void Rebuild(){
    for(int i=0;i<tot;i++)if(val[i][i]){
        for(int j=i+1;j<tot;j++)if(val[j][i])
            val[j]^=val[i],pos[j]^=pos[i];
    }
}
void Dfs(int p,int c,int S){
    if(num>=tot)return ;
    if(c==0){
        bitset<M>_v,_p;
        _v.reset(),_p.reset();
        for(int u=1;u<=cnt;u++)if(S>>(u-1)&1)
            for(int v=u+1;v<=cnt;v++)if(S>>(v-1)&1)
                _v.set(id[u][v]);
        sta[num]=S,_p.set(num),num+=Insert(_v,_p);
        return ;
    }
    if(p==0)return ;
    Dfs(p-1,c,S),Dfs(p-1,c-1,S|1<<(p-1));
}
void Starmap(int n,int m,int k,int p,vector<int>&u,vector<int>&v){
    cnt=n,tot=num=0;
    for(int u=1;u<=n;u++)
        for(int v=u+1;v<=n;v++)
            id[u][v]=tot++;
    for(int i=0;i<tot;i++)
        val[i]=pos[i]=0;
    Dfs(n,k,0),Rebuild();
    int ans=0;
    bitset<M>ret;
    for(int i=0;i<tot;i++)rk[i]=i;
    for(int t=1;t<=20000;t++){
        shuffle(rk,rk+tot,Rnd);
        bitset<M>now,cur;
        now.reset(),cur.reset();
        for(int i=0;i<m;i++)now.set(id[u[i]][v[i]]);
        for(int i=0;i<tot;i++){
            if((now^val[rk[i]]).count()>=now.count())
                now^=val[rk[i]],cur^=pos[rk[i]];
        }
        if(now.count()>ans)ans=now.count(),ret=cur;
    }
    report(ans);
    for(int i=0;i<num;i++)if(ret[i]){
        int S=sta[i];vector<int>nod;
        for(int u=1;u<=n;u++)if(S>>(u-1)&1)
            nod.push_back(u);
        invert(nod);
    }
}}

void init(int c,int t){return DYC::Init(c,t);}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    return DYC::Starmap(n,m,k,p,u,v);
}

