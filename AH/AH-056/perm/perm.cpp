#include "perm.h"
void init(int c, int t) {
    return;
}
int ans[30001],b[30001],N,c[30001];
void d(int l,int r){
    if(l==r){
        ans[l]=0;
        b[0]=l;
        return ;
    }
    int mid=(l+r)>>1;
    if(query(l,mid)>0)d(l,mid);
    else d(mid+1,r);
}
void dfs1(int l,int r,int x,int key){
    if(l==r){
        ans[l]=x;
        b[x]=l;
        return ;
    }
    int mid=(l+r+1)>>1;
    if(query(mid,key)>x)dfs1(mid,r,x,key);
    else dfs1(l,mid-1,x,key);
}
void dfs2(int l,int r,int x,int key){
    if(l==r){
        ans[l]=x;
        b[x]=l;
        return ;
    }
    int mid=(l+r)>>1;
    if(query(key,mid)>x)dfs2(l,mid,x,key);
    else dfs2(mid+1,r,x,key);
}
std::vector<int> perm(int n){
    std::vector<int> p(n);
    memset(ans,-1,sizeof(ans));
    N=n;
    d(0,n-1);
    int L,R;
    L=R=b[0];
    for(int i=1;i<n;i++){
        L=std::min(L,b[i-1]);
        R=std::max(R,b[i-1]);
        if(i==1){
            if(query(0,R)>=i+1)dfs1(0,R-1,i,R);
            else dfs2(R+1,n-1,i,R);
        }else{
            int t=query(L,R);
            if(t>=i+1){
                for(int j=L+1;j<R;j++){
                    if(ans[j]==-1){
                        ans[j]=i;
                        b[i]=j;
                        i++;
                    }
                    if(i==t)break;
                }
            }
            if(t<=i&&i<n){
                int pp=query(0,R);
                if(pp>=i+1)dfs1(0,L-1,i,R);
                else dfs2(R+1,n-1,i,L);
            }
        }
    }
    for(int i=0;i<n;i++){
        p[i]=ans[i];
    }
    return p;
}
std::vector<int> perm(int n){
    std::vector<int> p(n);
}
