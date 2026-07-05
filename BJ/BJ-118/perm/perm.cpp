#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int cc,tt,lst;
void init(int c,int t){
    cc=c,tt=t;
    return ;
}
int get0(int n){
    int l=0,r=n-1,mid,q;
    while(l<=r){
        if(r-l+1==1)return l;
        mid=(l+r)>>1;
        q=query(l,mid);
        if(q!=0)r=mid;
        else l=mid+1;
    }
    return -1;
}
int getl(int n,int nl,int nr,int tar){
    int mid,l=0,r=nl-1,q,pans;
    while(l<=r){
        mid=(l+r)>>1;
        q=query(mid,nr);
        if(q>tar){
            l=mid+1,pans=mid,lst=q;
        }else r=mid-1;
    }
    return pans;
}
int getr(int n,int nl,int nr,int tar){
    int mid,l=nr+1,r=n-1,q,pans;
    while(l<=r){
        mid=(l+r)>>1;
        q=query(nl,mid);
        if(q>tar){
            r=mid-1,pans=mid,lst=q;
        }else l=mid+1;
    }
    return pans;
}
bool vis[30005];
queue<int> qq;
vector<int> perm(int n){
    memset(vis,0,sizeof(vis));
    vector<int> ans(n,0);
    if(cc!=9&&cc!=10){
        int nl,nr;
        nl=nr=get0(n),lst=1;
        ans[nl]=0,vis[nl]=1;
        for(int i = 1;i<n;++i){
            if(lst>i){
                for(int j = nl+1;j<nr;++j){
                    if(!vis[j]){
                        ans[j]=i,vis[j]=1;
                        break;
                    }
                }
                continue;
            }
            int le=query(0,nr),pl;
            if(le>i){
                pl=getl(n,nl,nr,i);
                ans[pl]=i,vis[pl]=1,nl=pl;
            }else{
                pl=getr(n,nl,nr,i);
                ans[pl]=i,vis[pl]=1,nr=pl;
            }
        }
    }else{
        lst=1;int q;
        for(int i = 1;i<n;++i){
            q=query(0,i);
            if(lst==q){
                qq.push(i);
            }else{
                ans[i]=lst;
                for(int j = lst+1;j<q;++j){
                    ans[qq.front()]=j;
                    qq.pop();
                }
                lst=q;
            }
        }
    }
    return ans; 
}