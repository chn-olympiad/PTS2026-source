#include "perm.h"
#include <bits/stdc++.h>

#define mid (L+R>>1)
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,r,l) for(int i=(r);i>=(l);--i)
int guding=0;
void init(int c, int t) {
    if(c>=9&&c<=10)guding=1;
    return;
}
int P0(int L,int R){
    if(L==R)return L;
    if(query(L,mid))return P0(L,mid);
    return P0(mid+1,R);
}
std::vector<int> perm(int n) {
    int pos,Now_Mex=1;
    if(guding)pos=0;
    else pos=P0(0,n-1);
    int L=pos,R=pos;
    std::vector<int>ans(n),vis(n),z;ans[pos]=0;vis[0]=1;
    std::vector<Node>H;
    std::set<int>st;
    rep(i,1,n-1)st.insert(i);
    rep(i,pos+1,n-1){
        if(query)
    }
    int t=0;
    for(Node h:H){
        int i=z[t++],Flag=0;
        if(h.typ==0){
            rep(j,h.L+1,h.R) {
                int k=*st.begin();
                if(k==i+1){
                    st.erase(k);
                    Flag=1;
                    int _k=*st.begin();
                    ans[j]=_k,vis[_k]=1;
                    st.erase(k);
                }else{
                    ans[j]=k,vis[k]=1,st.erase(k);
                }
            }
            if(Flag) st.insert(i+1);
        } else {
            rep(j,h.L,h.R-1) {
                int k=*st.begin();
                if(k==i+1){
                    st.erase(k);
                    Flag=1;
                    int _k=*st.begin();
                    ans[j]=_k,vis[_k]=1;
                    st.erase(k);
                }else{
                    ans[j]=k,vis[k]=1,st.erase(k);
                }
            }
            if(Flag) st.insert(i+1);
        }           
    }
    return ans;
}
