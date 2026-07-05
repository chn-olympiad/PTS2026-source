#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N=30005;


int type=1;

void init(int c,int t){
    if(c==11||c==12) type=2;
    return;
}

int initial(int n){
    int l=0,r=n-1,mid;
    while(l<r){
        mid=(l+r)/2;
        if(query(l,mid)) r=mid;
        else l=mid+1;
    }
    return l;
}

int Findright(int x,int p0,int p1,int n){ //x找的内容 p端点
    int l=p1,r=n-1,mid;
    while(l<r){
        mid=(l+r)/2;
        if(query(p0,mid) > x) r=mid;
        else l=mid+1;
    }
    return l;
}   

int Findleft(int x,int p0,int p1){
    int l=0,r=p0,mid;
    while(l<r){
        mid=(l+r)/2;
        if(query(mid,p1) > x) l=mid+1;
        else r=mid;
    }
    return l-1;
}

int Find(int x,int p0,int p1,int n){
    if(query(p0,n-1)>x) return Findright(x,p0,p1,n);
    else return Findleft(x,p0,p1);
}

vector<int> perm(int n){
    if(type==2){
        vector<int> ans(n);
        int x0=initial(n);
        ans[x0]=0;
        int l=x0,r=x0,now=1;
        while(l&&r<n-1){
            if(query(l,r+1)>now) ans[++r]=now++;
            else ans[--l]=now++;
        }
        while(l) ans[--l]=now++;
        while(r<n-1) ans[++r]=now++;
        return ans;
    }else{
        vector<int> ans(n),use(n);
        queue<pair<int,int> > unuse;
        for(int i=0;i<n;i++) ans[i]=-1;
        int x0=initial(n);
        ans[x0]=0, use[0]=1;
        int nowFind=1,l=x0,r=x0;
        while(nowFind<n){
            int x=Find(nowFind,l,r,n);
            ans[x]=nowFind; use[nowFind]=1;
            int justFind=nowFind+1;
            if(x<l) unuse.push({x+1,l-1}),l=x;
            else unuse.push({r+1,x-1}),r=x;
            nowFind=query(l,r);
            while(justFind<nowFind){
                pair<int,int> xx=unuse.front();
                unuse.pop();
                if(xx.first>xx.second) continue;
                int p=xx.first;
                while(justFind<nowFind && p<=xx.second){
                    ans[p]=justFind,use[justFind++]=1;
                    p++;
                }
                if(p<=xx.second) unuse.push({p,xx.second});
            }
        }
        return ans;
    }
}