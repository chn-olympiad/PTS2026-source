#include "starmap.h"
#include<vector>
#include<cstring>

const int N=5e2+10;

std::vector<int> stk[N*N],cdd;
int sidx,ck,cur[N*N],rel,sn,cdcr;
bool vis[N][N];


void init(int c,int t){

}

void src1(){
    if(cdd.size()==ck){
        if(cur[sidx]<cdcr)cur[sidx]=cdcr,stk[sidx]=cdd;
        return;
    }
    cdd.emplace_back(cdd.size()?cdd.back()+1:0);
    for(int tcr=cdcr;cdd.back()+ck-cdd.size()<sn;cdd.back()++){
        cdcr=tcr;
        for(int j=0;j+1<cdd.size();j++){
            cdcr+=(vis[cdd[j]][cdd.back()]?-1:1);
        }
        src1();
    }
    cdd.pop_back();
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    sidx=0;
    rel=m;
    sn=n;
    for(int i=0;i<n;i++){
        memset(vis[i],0,n);
    }
    for(auto& i:u)i--;
    for(auto& i:v)i--;
    for(int i=0;i<m;i++)vis[u[i]][v[i]]=true;
    ck=k;
    while(1){
        sidx++;
        cur[sidx]=cdcr=0;
        stk[sidx].clear();
        cdd.clear();
        src1();
        if(!cur[sidx]){
            sidx--;
            break;
        }
        rel+=cur[sidx];
        for(int i=0;i+1<stk[sidx].size();i++){
            for(int j=i+1;j<stk[sidx].size();j++){
                vis[stk[sidx][i]][stk[sidx][j]]^=1;
            }
        }
    }
    report(rel);
    for(int i=1;i<=sidx;i++){
        for(auto& j:stk[i])j++;
        invert(stk[i]);
    }
}