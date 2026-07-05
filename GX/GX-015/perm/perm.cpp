#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int idx;
vector<int> ans;
int mem[105][105],mam[N];
int vis[N];
struct node{
    int l,r;
}lim[N],flim[N];
void init(int c, int t) {
    idx=c;
    return;
}
vector<int> perm(int n) {
    ans.clear();
    for(int i=1;i<=n;i++)
        ans.push_back(0);
    if(1<=idx && idx<=3){
        fill(vis,vis+n+1,0);
        for(int i=0;i<n;i++){
            lim[i].l=0,lim[i].r=n-1;
            flim[i].l=flim[i].r=n;
        }
        for(int l=0;l<n;l++)
            for(int r=l;r<n;r++){
                int x=query(l,r);
                mem[l][r]=x;
                for(int i=0;i<x;i++){
                    lim[i].l=max(lim[i].l,l);
                    lim[i].r=min(lim[i].r,r);
                }
                if(x){
                    if(flim[x].l==n){
                        flim[x].l=l;
                        flim[x].r=r;
                    }
                    else{
                        flim[x].l=min(flim[x].l,l);
                        flim[x].r=max(flim[x].r,r);
                    }
                }
            }
        for(int i=0;i<n;i++)
            if(mem[i][i]!=0){
                ans[i]=0;
                vis[i]=1;
                break;
            }
        ans[n-1]=mem[0][n-2];
        vis[n-1]=1;
        for(int i=0;i<n;i++){
            if(i==0 || i==mem[0][n-2]) continue;
            for(int j=lim[i].l;j<=lim[i].r;j++){
                if(vis[j] || flim[i].l<=j && j<=flim[i].r)
                    continue;
                ans[j]=i;
                vis[j]=1;
                break;
            }
        }
    }
    else if(4<=idx && idx<=8){
        fill(vis,vis+n+1,0);
        for(int i=0;i<n;i++){
            lim[i].l=0,lim[i].r=n-1;
            flim[i].l=flim[i].r=n;
        }
        int l=0,r;
        for(r=l;r<n;r++){
            int x=query(l,r);
            mem[l][r]=x;
            for(int i=0;i<x;i++){
                lim[i].l=max(lim[i].l,l);
                lim[i].r=min(lim[i].r,r);
            }
            if(x){
                if(flim[x].l==n){
                    flim[x].l=l;
                    flim[x].r=r;
                }
                else{
                    flim[x].l=min(flim[x].l,l);
                    flim[x].r=max(flim[x].r,r);
                }
            }
        }
        r=n-1;
        for(l=r;l>=0;l--){
            int x=query(l,r);
            mem[l][r]=x;
            for(int i=0;i<x;i++){
                lim[i].l=max(lim[i].l,l);
                lim[i].r=min(lim[i].r,r);
            }
            if(x){
                if(flim[x].l==n){
                    flim[x].l=l;
                    flim[x].r=r;
                }
                else{
                    flim[x].l=min(flim[x].l,l);
                    flim[x].r=max(flim[x].r,r);
                }
            }
        }
        //cout<<"\n\n";
        for(int i=0;i<n;i++)
            if(mem[0][i]!=0){
                //cout<<"i="<<i<<"\n";
                ans[i]=0;
                vis[i]=1;
                break;
            }
        ans[n-1]=mem[0][n-2];
        vis[n-1]=1;
        for(int i=0;i<n;i++){
            if(i==0 || i==mem[0][n-2]) continue;
            for(int j=lim[i].l;j<=lim[i].r;j++){
                if(vis[j] || flim[i].l<=j && j<=flim[i].r)
                    continue;
                ans[j]=i;
                vis[j]=1;
                break;
            }
        }
        // for(int x : ans)
        //     cout<<x<<" ";
        // cout<<"\n";
    }
    else if(idx==11 || idx==12){
        int l=-1,r=n,mid;
        while(l+1!=r){
            mid=(l+r)>>1;
            if(query(0,mid)==0)
                l=mid;
            else
                r=mid;
        }
        int pos=r;
        ans[pos]=0;
        l=r=pos;
        for(int i=1;i<n;i++){
            if(l-1>=0){
                if(query(l-1,r)!=i){
                    l--;
                    ans[l]=i;
                }
                else{
                    r++;
                    ans[r]=i;
                }
            }
            else{
                r++;
                ans[r]=i;
            }
        }
        // for(int x : ans)
        //     cout<<x<<" ";
        // cout<<"\n";
    }
    else{
        fill(vis,vis+n+1,0);
        for(int i=0;i<n;i++){
            lim[i].l=0,lim[i].r=n-1;
            flim[i].l=flim[i].r=n;
        }
        int l=0,r;
        for(r=l;r<n;r++){
            int x=query(l,r);
            mam[r]=x;
            for(int i=0;i<x;i++){
                lim[i].l=max(lim[i].l,l);
                lim[i].r=min(lim[i].r,r);
            }
            if(x){
                if(flim[x].l==n){
                    flim[x].l=l;
                    flim[x].r=r;
                }
                else{
                    flim[x].l=min(flim[x].l,l);
                    flim[x].r=max(flim[x].r,r);
                }
            }
        }
        r=n-1;
        for(l=r;l>=0;l--){
            int x=query(l,r);
            for(int i=0;i<x;i++){
                lim[i].l=max(lim[i].l,l);
                lim[i].r=min(lim[i].r,r);
            }
            if(x){
                if(flim[x].l==n){
                    flim[x].l=l;
                    flim[x].r=r;
                }
                else{
                    flim[x].l=min(flim[x].l,l);
                    flim[x].r=max(flim[x].r,r);
                }
            }
        }
        //cout<<"\n\n";
        for(int i=0;i<n;i++)
            if(mam[i]!=0){
                //cout<<"i="<<i<<"\n";
                ans[i]=0;
                vis[i]=1;
                break;
            }
        ans[n-1]=mam[n-2];
        vis[n-1]=1;
        for(int i=0;i<n;i++){
            if(i==0 || i==mem[0][n-2]) continue;
            for(int j=lim[i].l;j<=lim[i].r;j++){
                if(vis[j] || flim[i].l<=j && j<=flim[i].r)
                    continue;
                ans[j]=i;
                vis[j]=1;
                break;
            }
        }
    }
    return ans;
}
