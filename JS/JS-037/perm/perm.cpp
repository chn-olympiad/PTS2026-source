#include<bits/stdc++.h>
#include "perm.h"
#define N 30005
using namespace std;
int vis[N],pre[N],suf[N],lef[N],rig[N];
vector<int>ans;
void init(int c,int T){return;}
vector<int>perm(int n){
    ans.clear();
    for(int i=0;i<=n;i++)vis[i]=0;
    suf[0]=1;
    for(int i=1;i<=n;i++){
        pre[i]=i-1;
        suf[i]=i+1;
        lef[i-1]=n+1;
        rig[i-1]=n+1;
        ans.push_back(n);
    }
    pre[n+1]=n;
    int l=0,r=0,lst;
    lef[n-1]=n;
    rig[0]=n;
    for(int i=n-2;i>=0;i--){
        lef[i]=query(0,i);
        if(lef[i]==0){
            l=i+1;
            r=i+1;
            break;
        }
    }
    ans[l]=0;
    vis[0]=1;
    suf[pre[l+1]]=suf[l+1];
    pre[suf[l+1]]=pre[l+1];
    lst=1;
    int op;
    if(lef[l]>1){
        op=0;
        rig[l]=1;
    }
    else{
        op=1;
        rig[l]=query(l,n-1);
    }
    while(l>0||r<n-1){
        if(!op){
            while(rig[l]<lef[r]){
                l--;
                if(rig[l]==n+1)rig[l]=query(l,n-1);
                if(rig[l]>rig[l+1]){
                    int now=l;
                    while(lst<min(lef[r],rig[l])){
                        ans[now]=lst;
                        suf[pre[now+1]]=suf[now+1];
                        pre[suf[now+1]]=pre[now+1];
                        vis[lst]=1;
                        while(vis[lst])lst++;
                        now=suf[now+1]-1;
                    }
                }
            }
        }
        else{
            while(lef[r]<rig[l]){
                r++;
                if(lef[r]==n+1)lef[r]=query(0,r);
                if(lef[r]>lef[r-1]){
                    int now=r;
                    while(lst<min(lef[r],rig[l])){
                        ans[now]=lst;
                        suf[pre[now+1]]=suf[now+1];
                        pre[suf[now+1]]=pre[now+1];
                        vis[lst]=1;
                        while(vis[lst])lst++;
                        now=pre[now+1]-1;
                    }
                }
            }
        }
        op=(op^1);
    }
    return ans;
}