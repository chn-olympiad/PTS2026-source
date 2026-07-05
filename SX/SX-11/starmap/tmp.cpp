#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
const ull mod=998244353;
unordered_map<ull,bool> mp;
int a[512],cnt,pi,ansp;
vector<int> ans,pe[128];
struct node{
    bool st[20][20];
};
int n1,k1;
ull com(node a){
    ull res=0;
    for(int i=1;i<=n1;i++){
        for(int j=1;j<i;j++) res=res*mod+a.st[i][j];
    }
    return res;
}
bool fi[512];
void fik(int u,int lt){
    if(u==k||pi>110){
        pi++;
        for(int i=0;i<k1;i++) pe[pi].push_back(a[i]);
        return ;
    }
    for(int i=lt+1;i<=n1-u;i++){
        if(fi[i]) continue;
        a[u]=i;
        fi[i]=1;
        fik(u+1i);
        fi[i]=0;
    }
}
void print(int n){
    for(int i=0;i<n;i++){
        for(int j=0;j<i;j++) cout<<st[i][j]<<" ";
        cout<<"\n";
    }
}
void print2(int k,int t){
    for(int i=0;i<k;i++) cout<<pe[t][i]<<" ";
    cout<<"\n";
}
void dfs(int u,node nw,vector<int> now){
    if(u>12) return ;
    int k=pe[t].size();
    ull cp=com(nw);
    if(mp[cp]) return ;
    mp[cp]=1;
    now.push_back(t);
    //printf("before:\n");
    //print(n);
    //cout<<t<<"\n";
    //print2(k,t);
    for(int i=0;i<k;i++){
        for(int j=0;j<k;j++){
            if(nw.st[pe[t][i]][pe[t][j]]) nw.st[pe[t][i]][pe[t][j]]=nw.st[pe[t][j]][pe[t][i]]=0;
            else nw.st[pe[t][i]][pe[t][j]]=nw.st[pe[t][j]][pe[t][i]]=1;
        }
    }
    //print(n);
    int sum=0;
    for(int i=1;i<=n1;i++) for(int j=1;j<i;j++) sum+=nw.st[i][j];
    if(sum>=ansp) ans=now,ansp=sum;
    for(int i=1;i<=pi;i++) dfs(u+1,nw,now);
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
        node a;
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) a.st[i][j]=0;
        for(int i=0;i<m;i++){
            a.st[u[i]+1][v[i]+1]=1;
            a.st[v[i]+1][u[i]+1]=1;
        }
        n1=n,k1=k;
        fik(1,1);
        for(int i=1;i<=pi;i++){
            for(int j=0;j<pe[i].size();j++) cout<<pe[i][j]<<" ";
            cout<<"\n";
        }

} 
