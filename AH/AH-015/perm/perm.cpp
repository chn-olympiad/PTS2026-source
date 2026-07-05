#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int tid,int t){return;}
int a[30010],b[30010];bool vis[30010];
vector<int> perm(int n){
    vector<int> res(n);
    for(int i=0;i<n;i++)res[i]=-1,vis[i]=0;
    int pos=n-1;a[n-1]=0;
    for(int i=0;i<n-1;i++){
        a[i]=query(i+1,n-1);
        if(!i||a[i]!=a[i-1])res[i]=a[i],vis[a[i]]=1;
        if(!a[i]){pos=i;break;}
    }
    for(int i=n-1;i>pos;i--){
        b[i]=query(0,i-1);
        if(i==n-1||b[i]!=b[i+1])res[i]=b[i],vis[b[i]]=1;
    }
    int l=0,r=n-1;
    for(int i=n-1;i>=0;i--){
        if(vis[i])continue;
        while(l<pos&&res[l]!=-1)l++;
        while(r>pos&&res[r]!=-1)r--;
        if(r==pos||l<pos&&a[l]>b[r])res[l++]=i;
            else res[r--]=i;
    }
    return res;
}