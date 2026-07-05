#include "starmap.h"
#include<algorithm>
#include<iostream>
#include<cstring>
#include<bitset>
#include<cmath>
using namespace std;
const int MAXN=5e2+10;
const int MAXP=2e5+10;
bitset<MAXN> g[MAXN];
void init(int c, int t) {
    return;
}
vector<int> opt[MAXN];
vector<int> S(vector<int> &x,int k){
    vector<int> ret;
    random_shuffle(x.begin(),x.end());
    for(int i=1;i<=k;i++){
        ret.push_back(x[i-1]);
    }
    return ret;
}
int cnt=0;
void Add(int n,vector<int> &x){
    int sz=x.size();
    for(int i=0;i<sz;i++){
        for(int j=i+1;j<sz;j++){
            int u=x[i],v=x[j];
            if(u>v){
                swap(u,v);
            }
            if(g[u][v]){
                cnt--;
                g[u][v]=0;
            }
            else{
                cnt++;
                g[u][v]=1;
            }
        }
    }
}
bool flag[MAXN];
int ans;
vector<int> ans_opt[MAXN];
void Get_ans(int p){
    ans=cnt;
    for(int i=1;i<=p;i++){
        ans_opt[i]=opt[i];
    }
}
void SA(int n,int k,int p){
    for(int i=1;i<=p;i++){
        if(opt[i].size()){
            Add(n,opt[i]);
        }
    }
    vector<int> tmp;
    for(int i=1;i<=n;i++){
        tmp.push_back(i);
    }
    for(int i=1;i<=p;i++){
        opt[i]=S(tmp,k);
    }
    for(int i=1;i<=p;i++){
        Add(n,opt[i]);
    }
    vector<int> nw;
    int e=cnt;
    for(double t=2000;t>=0.003;t*=0.998){
        if(cnt>ans){
            Get_ans(p);
        }
        int pos=rand()%p+1;
        nw=S(tmp,k); 
        if(rand()%3==1){
            nw.clear();
        }
        Add(n,opt[pos]);
        Add(n,nw);
        int ne=cnt,de=ne-e;
        if(de>0||1.0*rand()/RAND_MAX<exp(de/t)){
            e=ne;
            opt[pos]=nw;
        }
        else{
            Add(n,opt[pos]);
            Add(n,nw);
        }
    }
}
void Clear(){
    memset(g,0,sizeof(g));
    memset(flag,0,sizeof(flag));
    memset(opt,0,sizeof(opt));
    memset(ans_opt,0,sizeof(ans_opt));
    ans=cnt=0;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    Clear();
    for(int i=0;i<m;i++){
        if(u[i]>v[i]){
            swap(u[i],v[i]);
        }
        g[u[i]][v[i]]=1;
        cnt++;
    }
    for(int i=1;i<=10;i++){
        SA(n,k,p);
    }
    report(ans);
    for(int i=1;i<=p;i++){
        if(ans_opt[i].size()){
            invert(ans_opt[i]);
        }
    }
}
