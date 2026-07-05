#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int C,T;
void init(int c, int t) {
    C=c,T=t;
    return;
}
const int N=3e4+10;
int L[N],R[N];
int qry(int l,int r){
    if(l==0){
        if(L[r]>=0)return L[r];
        else return L[r]=query(l,r);
    }else{
        if(R[l]>=0)return R[l];
        else return R[l]=query(l,r);        
    }
}
std::vector<int> perm(int n) {
    for(int i=0;i<n;i++){
        L[i]=R[i]=-1;
    }
    L[n-1]=n;
    R[0]=n;
    int p0=0;
    for(int i=n-1;i>0;i--){
        if(qry(0,i)==0){p0=i+1;break;}
    }
    vector<int>ans(n,0);
    vector<bool>vis(n,0);
    int l=p0,r=p0;
    vis[p0]=1;
    int now=1;
    while(r-l+1<n){
        if(qry(l,n-1)>now){
            while(r+1<n){
                r++;
                int res=qry(0,r);
                if(res>now){
                    ans[r]=now;
                    vis[r]=1;
                    now++;
                    int rs=qry(l,n-1);
                    if(res>now and rs>now){
                        // if(rs>=res){
                            int mi=min(rs,res);
                            for(int i=r-1;i>l and now<mi;i--){
                                if(!vis[i])ans[i]=now,now++,vis[i]=1;
                            }
                        // }
                    }
                    break;
                }
            }
        }else{
            while(l>0){
                l--;
                int res=qry(l,n-1);
                if(res>now){
                    ans[l]=now;
                    vis[l]=1;
                    now++;
                    int ls=qry(0,r);
                    if(res>now and ls>now){
                        // if(rs>=res){
                            int mi=min(ls,res);
                            for(int i=l+1;i<r and now<mi;i++){
                                if(!vis[i])ans[i]=now,now++,vis[i]=1;
                            }
                        // }
                    }   
                    break;                 
                }
            }            
        }
    }
    if(now==n-1){
        for(int i=0;i<n;i++){
            if(!vis[i])ans[i]=now;
        }
    }
    return ans;
}
