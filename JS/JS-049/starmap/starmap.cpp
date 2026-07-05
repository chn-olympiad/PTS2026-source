#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 510;
int a[N][N],g[N],tot;
void init(int c,int t) {
    return;
}
struct cmp{
    bool operator()(int x,int y){
        return g[x]<g[y];
    }
};
priority_queue<int,vector<int>,cmp> pq;
vector<int> s[2*N*N+5*N+5];
int cnt=0;
void starmap(int n,int m,int k,int p,std::vector<int> u,
    std::vector<int> v){
    cnt=0;
    tot=m;
    for(int i=0;i<m;i++){
        a[u[i]][v[i]]=a[v[i]][u[i]]=1;
        g[u[i]]++;
        g[v[i]]++;
    }
    for(int i=1;i<=n;i++) pq.push(i);
    vector<int> t(k);
    while(1){
        for(int i=0;i<k;i++){
            t[i]=pq.top();
            pq.pop();
        }
        int lt=tot;
        for(int i=0;i<k;i++){
            for(int j=i+1;j<k;j++){
                int x=t[i],y=t[j];
                if(a[x][y]){
                    g[x]--;
                    g[y]--;
                    tot--;
                }
                else{
                    g[x]++;
                    g[y]++;
                    tot++;
                }
            }
        }
        if(tot<=lt){
            report(lt);
            break;
        }
        s[++cnt]=t;
        for(int i=0;i<k;i++) pq.push(t[i]);
    }
    for(int i=1;i<=cnt;i++) invert(s[i]);
}
