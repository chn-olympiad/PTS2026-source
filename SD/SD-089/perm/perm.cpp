#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int tes,a[100010];
void init(int c,int t){
    tes=c;
    return;
}
vector<int> ans;
int pos,nn;
struct Node{
    int l,r,val;
}tr[300010];
void build(int p,int l,int r){
    tr[p].l=l,tr[p].r=r,tr[p].val=-1;
    if(l==r)return;
    int mid=(l+r)>>1;
    build(p<<1,l,mid),build(p<<1|1,mid+1,r);
}
void getval(int p){
    if(tr[p].l==tr[p].r){
        pos=p;
        if(tes==11||tes==12){
            int l=tr[p].l,r=tr[p].r,lst=0;ans[l]=0;
            while(l>0&&r<nn-1){
                int t=query(l-1,r)-1;
                if(t==lst+1)l--,lst++,ans[l]=lst;
                else r++,lst++,ans[r]=lst;
            }
            while(l>0)l--,lst++,ans[l]=lst;
            while(r<nn-1)r++,lst++,ans[r]=lst;
            return;
        }
        // if(tes==13||tes==14){
            int l=tr[p].l,r=tr[p].r,lst=0;ans[l]=0;
            vector<int> emp;
            while(l>0||r<nn-1){
                int t=query(0,r)-1;
                if(t^lst){
                    int ll=0,rr=l-1,anss=0;
                    while(ll<=rr){
                        int mid=(ll+rr)>>1;
                        if(query(mid,r)-1!=lst)ll=mid+1,anss=mid;
                        else rr=mid-1;
                    }
                    for(int i=anss+1;i<l;i++)emp.push_back(i);
                    lst++,ans[anss]=lst;
                    int lim=query(anss,r)-1;
                    while(lst<lim)lst++,ans[emp.back()]=lst,emp.pop_back();
                    l=anss;
                }
                else{
                    int ll=r+1,rr=nn-1,anss=nn-1;
                    while(ll<=rr){
                        int mid=(ll+rr)>>1;
                        if(query(l,mid)-1!=lst)rr=mid-1,anss=mid;
                        else ll=mid+1;
                    }
                    for(int i=r+1;i<anss;i++)emp.push_back(i);
                    lst++,ans[anss]=lst;
                    int lim=query(l,anss)-1;
                    while(lst<lim)lst++,ans[emp.back()]=lst,emp.pop_back();
                    r=anss;
                }
            }
        // }
        return;
    }
    tr[p<<1].val=query(tr[p<<1].l,tr[p<<1].r)-1;
    if(tr[p<<1].val>=0)getval(p<<1);
    else tr[p<<1|1].val=query(tr[p<<1|1].l,tr[p<<1|1].r)-1,getval(p<<1|1);
}
vector<int> perm(int n){
    nn=n;
    ans.clear();
    for(int i=0;i<n;i++)ans.push_back(-1);
    if(tes==9||tes==10){
        for(int i=0;i<n;i++)a[i]=query(0,i)-1;
        ans[0]=0;
        int idx=0;
        for(int i=1,lst=0;i<n;i++){
            if(a[i]^a[i-1]){
                lst++,ans[i]=lst;
                while(lst<a[i]){
                    while(ans[idx]>=0)idx++;
                    lst++,ans[idx]=lst;
                }
            }
        }
        return ans;
    }
    build(1,0,n-1);
    getval(1);
    // if(tes==11||tes==12||tes==13||tes==14)
    return ans;
    // int l=tr[pos].l,r=tr[pos].r,lst=0;
    // ans[l]=0;
    // while(tr[pos].val==lst)pos>>=1;
    
}
