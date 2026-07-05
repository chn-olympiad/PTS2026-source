#include<iostream>
#include<cstdio>
#include<queue>
#include<vector>
#include<algorithm>
using namespace std;
int c,n,u,v,m,s,t,o1,o2,r,rk[2100],fa[2100],in[2100],tot,ys;
vector<int>e[2100];
struct node{
    int i,l;
    vector<int>a;
}a[2100],p,py,lst;
bool operator<(node x,node y){
    for(int i=0;i<x.l&&i<y.l;i++){
        if(x.a[i]<y.a[i])return 1;
        if(x.a[i]>y.a[i])return 0;
    }
    return x.l<y.l;
}
priority_queue<node>q;
void dfs(int u,int fa1){
    fa[u]=fa1;
    in[u]=0;
    for(int v:e[u]){
        if(v==fa1)continue;
        dfs(v,u);
        in[u]++;
    }
}
bool cmp(int x,int y){
    return x>y;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&c);
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    scanf("%d",&m);
    while(m--){
        scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
        dfs(s,0);
        tot=0;
        for(int i=1;i<=n;i++)rk[i]=0;
        for(int i=1;i<=n;i++){
            a[i].i=i,a[i].l=0,a[i].a.clear();
            if(!in[i])q.push(a[i]);
        }
        ys=0;
        lst.l=-1;
        py.l=-1;
        while(!q.empty()){
            p=q.top();
            q.pop();
            if(p.i==t)py=p;
            if(py.l!=-1&&py<p)ys++;
            if(lst.l==-1||lst<p)rk[p.i]=++tot,lst=p;
            else rk[p.i]=rk[lst.i];
            a[fa[p.i]].a.push_back(rk[p.i]);
            a[fa[p.i]].l++;
            in[fa[p.i]]--;
            if(!in[fa[p.i]]){
                sort(a[fa[p.i]].a.begin(),a[fa[p.i]].a.end(),cmp);
                q.push(a[fa[p.i]]);
            }
        }
        if(ys+1<=r)printf("1\n");
        else printf("0\n");
    }
    return 0;
}
/*
cd /home/noilinux/FJ-SX0034/industry
g++ industry.cpp -o industry.o -std=gnu++14 -O2 -static
./industry.o

0
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
1
4 9 0 0 2
*/