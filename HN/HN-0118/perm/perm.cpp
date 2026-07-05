#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=1e5+5;
int a[N],f[N],vis[N],y,mid;
void init(int c, int t) {
    return;
}
int find(int x){
    if(f[x]==x) return x;
    return f[x]=find(f[x]);
}
void del(int pos,int val){
    f[pos]=find(pos+1);
    a[pos]=val;
    vis[val]=pos;
}
std::vector<int> perm(int n) {
    for(int i=0;i<=n;i++){
        f[i]=i;
        vis[i]=-1;
    }
    y=-1;
    for(int i=n-2;i>=0;i--){
        int x=query(0,i);
        if(x!=y){
            del(i+1,x);
            y=x;
        }
        mid=i+1;
        if(x==0) break;
    }

    y=-1;
    for(int i=1;i<=mid;i++){
        int x=query(i,n-1);
        if(x!=y){
            del(i-1,x);
            y=x;
        }
    }
    int l=mid,r=mid;
    for(int i=1;i<n;i++){
        if(vis[i]!=-1){
            if(vis[i]<l) l=vis[i];
            if(vis[i]>r) r=vis[i];
        }
        else{
            del(find(l),i);
        }
    }

    vector<int>c;
    for(int i=0;i<n;i++)
        c.push_back(a[i]);
    return c;
}