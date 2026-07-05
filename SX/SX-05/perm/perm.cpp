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
    set<int>wz;
    for(int i=0;i<n;i++){
        L[i]=R[i]=-1;
        wz.insert(i);
    }
    L[n-1]=n;
    R[0]=n;
    int p0=0;
    for(int i=n-1;i>0;i--){
        if(qry(0,i)==0){p0=i+1;break;}
    }
    vector<int>ans(n,0);
    int l=p0,r=p0;
    wz.erase(p0);
    int now=1;
    while(r-l+1<n){
        if(qry(l,n-1)>now){
            while(r+1<n){
                r++;
                int res=qry(0,r);
                if(res>now){
                    ans[r]=now;
                    wz.erase(r);
                    now++;
                    int rs=qry(l,n-1);
                    if(res>now and rs>now){
                            int mi=min(rs,res);
                            auto nxt=wz.lower_bound(l);
                            vector<int>del;
                            while(now<mi){
                                ans[*nxt]=now;
                                del.push_back(*nxt);
                                now++;
                                nxt++;
                            }
                            for(int x:del)wz.erase(x);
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
                    wz.erase(l);
                    now++;
                    int ls=qry(0,r);
                    if(res>now and ls>now){
                            int mi=min(ls,res);
                            auto nxt=wz.lower_bound(l);
                            vector<int>del;
                            while(now<mi){
                                ans[*nxt]=now;
                                del.push_back(*nxt);
                                now++;
                                nxt++;
                            }
                            for(int x:del)wz.erase(x);                            
                    }   
                    break;                 
                }
            }            
        }
    }
    return ans;
}
