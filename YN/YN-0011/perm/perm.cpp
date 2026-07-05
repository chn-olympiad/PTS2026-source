#include "perm.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
int solve(int l,int r,int L,int R,int aim){
    if(l>R){
        while(l<r){
            int mid=l+r>>1;
            if(query(L,mid)==aim)l=mid+1;
            else r=mid;
        }
    }
    else{
        while(l<r){
            int mid=l+r+1>>1;
            if(query(mid,R)==aim)r=mid-1;
            else l=mid;
        }
    }
    return l;
}
std::vector<int> perm(int n) {
    std::vector<int>ans;
    int pos[30010],aans[30010];
    bool vis[30010]={};
    memset(pos,-1,sizeof(pos));
    int l=0,r=n-1;
    while(l<r){
        int mid=l+r>>1;
        if(query(l,mid)>0)r=mid;
        else l=mid+1;
    }
    pos[0]=l;vis[l]=1;
    int preaim=0,prel=l;
    while(r<n-1||l>0){
        int aim=query(l,r);
        if(query(0,r)==aim)pos[aim]=solve(r+1,n-1,l,r,aim),r=pos[aim];
        else pos[aim]=solve(0,l-1,l,r,aim),l=pos[aim];
        vis[pos[aim]]=1;
        for(int i=preaim+1,j=prel;i<=aim-1;i++){
            while(vis[j]){
                j++;
            }
            pos[i]=j;
            vis[j]=1;
        }
        preaim=aim;
        prel=l;
    }
    for(int i=0,j=0;i<n;i++){
        if(pos[i]!=-1)aans[pos[i]]=i;
        else{
            while(vis[j]){
                j++;
            }
            aans[j]=i;
            vis[j]=1;
        }
    }
    for(int i=0;i<n;i++)ans.push_back(aans[i]);
    return ans;
}
