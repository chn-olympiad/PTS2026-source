#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<queue>
#include "perm.h"
using namespace std;
const int N=4e4+5;
int n,C;
int H[N],L[N];
int vis[N];
void init(int c,int T){
    C=c;
    return ;
}
vector <int> perm(int n) {
    memset(L,-1,sizeof L);
    // cerr<<C<<'\n';
    if(11<=C&&C<=12){
        int l=0,r=n-1;
        while(l<r){
            int mid=(l+r)>>1;
            if(query(l,mid)==0) l=mid+1;
            else r=mid;
        }
        int p0=l;//place_0
        L[p0]=0;
        l=p0-1,r=p0+1;
        if(p0==0){
            for(int i=1;i<n;i++){
                L[i]=L[i-1]+1;
            }
        }
        else if(p0==n-1){
            for(int i=n-2;i>=0;i--){
                L[i]=L[i+1]+1;
            }
        }
        else{
            priority_queue < int,vector<int>,greater<int> > q;
            memset(vis,0,sizeof vis);
            vis[0]=1;
            for(int i=0;i<n;i++) q.push(i);
            L[l]=query(p0,n-1);
            vis[L[l]]=1;
            L[r]=query(0,p0);
            vis[L[r]]=1;
            for(;l-1>=0;l--){
                int t;
                while(1){
                    t=q.top();
                    q.pop();
                    if(vis[t]==1) continue;
                    else{
                        vis[t]=1;
                        break;
                    }
                }
                L[l-1]=t;
            }
            for(;r+1<n;r++){
                int t;
                while(1){
                    t=q.top();
                    q.pop();
                    if(vis[t]==1) continue;
                    else{
                        vis[t]=1;
                        break;
                    }
                }
                L[r+1]=t;
            }
        }
    }
    else if(9<=C&&C<=10){
        L[0]=0;
        int lst=-1;
        for(int i=1;i<n;i++){
            if(query(0,i)==i+1) L[i]=i;
            else{
                lst=i;
                break;
            }
        }
        if(lst!=-1){
            int t=lst;
            for(int i=n-1;i>=lst;i--){
                L[i]=t;
                t++;
            }
        }
    }
    else{
        memset(vis,0,sizeof vis);
        priority_queue < int,vector<int>,greater<int> > q;
        for(int i=1;i<n;i++) q.push(i);
        int l=0,r=n-1;
        while(l<r){
            int mid=(l+r)>>1;
            if(query(l,mid)==0) l=mid+1;
            else r=mid;
        }
        int p0=l;//place_0
        L[p0]=0;
        vis[0]=1;
        l=r=p0;
        int nxt=1,pn;//nxt,place_nxt
        while(1){
            // cerr<<'\n';
            // cerr<<l<<' '<<r<<' '<<nxt<<'\n';
            if(query(l,n-1)==nxt){//in the left
                // cerr<<"in the left\n";
                // for(int i=0;i<n;i++) cerr<<L[i]<<' ';
                // cerr<<'\n';
                int ll=0,rr=l-1;
                while(ll<rr){
                    int mid=(ll+rr+1)>>1;
                    // cerr<<ll<<" "<<rr<<' '<<mid<<'\n';
                    if(query(mid,r)==nxt) rr=mid-1;
                    else ll=mid;
                }
                // cerr<<pn<<'\n';
                pn=ll;
                L[pn]=nxt;
                vis[nxt]=1;
                // cerr<<pn+1<<' '<<r<<'\n';
                for(int i=pn+1;i<=r;i++){
                    if(L[i]!=-1) continue;
                    int t;
                    while(1){
                        t=q.top();
                        q.pop();
                        if(t==nxt) break;
                        if(vis[t]==1) continue;
                        else{
                            vis[t]=1;
                            break;
                        }
                    }
                    if(t==nxt) break;
                    L[i]=t;
                }
                l=pn;
            }
            else{//in the right
                // cerr<<"in the right\n";
                // for(int i=0;i<n;i++) cerr<<L[i]<<' ';
                // cerr<<'\n';
                int ll=r+1,rr=n-1;
                while(ll<rr){
                    int mid=(ll+rr)>>1;
                    if(query(l,mid)==nxt) ll=mid+1;
                    else rr=mid;
                }
                pn=ll;
                L[pn]=nxt;
                vis[nxt]=1;
                // cerr<<l<<' '<<pn-1<<'\n';
                for(int i=l;i<=pn-1;i++){
                    if(L[i]!=-1) continue;
                    int t;
                    while(1){
                        t=q.top();
                        q.pop();
                        if(t==nxt) break;
                        if(vis[t]==1) continue;
                        else{
                            vis[t]=1;
                            break;
                        }
                    }
                    if(t==nxt) break;
                    L[i]=t;
                }
                r=pn;
            }
            nxt=query(l,r);
            if(nxt==n) break;
        }
        while(!q.empty()){
            int t=q.top();
            q.pop();
            if(vis[t]) continue;
            vis[t]=1;
            for(int i=0;i<n;i++){
                if(L[i]==-1) L[i]=t;
            }
        }
    }
    vector <int> ans_L;
    for(int i=0;i<n;i++) ans_L.push_back(L[i]);
    // for(int i=0;i<n;i++) cerr<<L[i]<<' ';
    // cerr<<'\n';
    return ans_L;
}
/*
0 1
6
4 2 3 5 0 1
*/
/*
0 1
6
4 2 3 0 1 5
*/
/*
11 2
6
0 1 2 3 4 5
6
4 3 2 0 1 5
*/
/*
9 1
6
0 1 2 4 5 3
*/