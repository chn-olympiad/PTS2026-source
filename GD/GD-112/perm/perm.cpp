#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=1e5+7;
const int mod=0;
bool use[N];
int res[N];
vector<int>a;
vector<int>b;
vector<int>out;
int find(int n){
    int l=1,r=n,mid;
    while(l<r){
        mid=(l+r)>>1;
        int v=query(l-1,mid-1);
        if(v==0) l=mid+1;
        else r=mid;
    }
    return l;
}
void init(int c, int t){
	return;
}
vector<int>perm(int n){
    for(int i=1;i<=n;i++) res[i]=-1;
    for(int i=0;i<=n;i++) use[i]=false;
    out.clear();
    a.clear(),b.clear();
    int pos0=find(n);
    res[pos0]=0,use[0]=true;
    int lst=query(0,pos0-1);
    for(int i=pos0+1;i<=n;i++){
        int v=query(0,i-1);
        if(lst!=v){
            res[i]=lst,use[lst]=true,lst=v;
        }
    }
    lst=query(pos0-1,n-1);
    for(int i=pos0-1;i>=1;i--){
        int v=query(i-1,n-1);
        if(lst!=v){
            res[i]=lst,use[lst]=true,lst=v;
        }
    }
    for(int i=n;i>pos0;i--){
        if(res[i]!=-1) b.push_back(i);
    }
    for(int i=1;i<pos0;i++){
        if(res[i]!=-1) a.push_back(i);
    }
    int l=pos0-1,r=pos0+1,cur=0;
    while((!a.empty())&&(!b.empty())){
        if(res[a.back()]<res[b.back()]){
            int p=a.back();
            while(p<l){
                while(use[cur]) cur++;
                res[l]=cur,use[cur]=true;
                l--;
            }
            l=p-1;
            a.pop_back();
        }else{
            int p=b.back();
            while(p>r){
                while(use[cur]) cur++;
                res[r]=cur,use[cur]=true;
                r++;
            }
            r=p+1;
            b.pop_back();
        }
    }
    while((!a.empty())){
    	int p=a.back();
        while(p<l){
            while(use[cur]) cur++;
            res[l]=cur,use[cur]=true;
            l--;
        }
        l=p-1;
        a.pop_back();
	}
	while(!b.empty()){
		int p=b.back();
        while(p>r){
            while(use[cur]) cur++;
            res[r]=cur,use[cur]=true;
            r++;
        }
        r=p+1;
        b.pop_back();
	}
    for(int i=1;i<=n;i++){
        out.push_back(res[i]);
    }
    return out;
}