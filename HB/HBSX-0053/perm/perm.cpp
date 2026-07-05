#include<bits/stdc++.h>
#include "perm.h"
const int M=3e4+5;
using namespace std;
vector<int> ans;
int cc;
int N;
bool ud[M];
//struct b{
//    int lt,rt,id;
//}bd[M];
void init(int c,int t){
    cc=c;
    return;
}
int fnd(int x,int l,int r){
    int op=query(l,r);
    if(op>x){
        return -op;
    }
    op=query(0,r);
    int cl,cr;
    if(cc>=11&&cc<=12)
        if(op>x){
            for(int i=l;i>=0;i--){
                if(query(i,r)>x){
                    ans[i]=x;
                    return i;
                }
            }
        }
        else{
            for(int i=r;i<N;i++){
                if(query(l,i)>x){
                    ans[i]=x;
                    return i;
                }
            }
        }
    if(op>x){
        cl=0,cr=l;
        while(cl<cr-1){
            int mid=(cl+cr)/2;
            int op=query(mid,r);
            if(op>x){
                cl=mid;
            }
            else{
                cr=mid;
            }
        }
        if(query(cr,r)>x)
            ans[cr]=x;
        else
            ans[cl]=x;
        ud[x]=1;
        return cl;
    }
    else{
        cl=r,cr=N-1;
        while(cl<cr-1){
            int mid=(cl+cr)/2;
            int op=query(l,mid);
            if(op==x){
                cl=mid;
            }
            else{
                cr=mid;
            }
        }
        if(query(l,cl)>x)
            ans[cl]=x;
        else
            ans[cr]=x;
        ud[x]=1;
        return cr;
    }
}
//bool cmp(b p,b q){
//    if(p.lt!=q.lt) return p.lt<q.lt;
//    return p.rt<q.rt;
//}
vector<int> perm(int n){
    N=n;
    ans.resize(n);
    for(int i=0;i<n;i++) ans[i]=-1;
    memset(ud,0,sizeof(ud));
    //memset(bd,0,sizeof(bd));
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)/2;
        int op=query(l,mid);
        if(op==0){
            l=mid+1;
        }
        else{
            r=mid;
        }
    }
    ans[l]=0;
    ud[0]=1;
    for(int i=1;i<n;i++){
        int pos=fnd(i,l,r);
        if(pos<0){
            pos=-pos;
            //for(int j=i+1;j<pos;j++){
                //bd[j].lt=l;bd[j].rt=r;bd[j].id=j;
            //}
            int j=i;
            for(int x=l+1;x<r;x++){
                if(ans[x]==-1){
                    ans[x]=j;
                    ud[j]=1;
                    j++;
                }
                if(j>=pos) break;
            }
            i=pos-1;
            continue;
        }
        l=min(l,pos);
        r=max(r,pos);
    }
    int hd=0;
    for(int i=0;i<n;i++){
        if(ans[i]==-1){
            while(ud[hd]==0){
                hd++;
            }
            ans[i]=hd;
        }
    }
    return ans;
}
