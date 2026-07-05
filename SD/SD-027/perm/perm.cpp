#include "perm.h"
#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
#include<map>
#define ll long long
using namespace std;
int C;
const int N=3e4+5;
int n;
void init(int c, int t) {
	C=c;
    return;
}
map<pair<int,int>,int> his;
int a[N],b[N];
int vis[N];
vector<int> ans;
int Query(int l,int r){
	if(his.find({l,r})!=his.end()) return his[{l,r}];
	else{
		his[{l,r}]=query(l,r);
		return his[{l,r}];
	}
}
int ef_left(int L,int R,int val){
	int l=0,r=L-1;
	while(l<r){
		int mid=(l+r+1)/2;
		if(Query(mid,R)<=val) r=mid-1;
		else l=mid;
	}
	return l;
}
int ef_right(int L,int R,int val){
	int l=R+1,r=n-1;
	while(l<r){
		int mid=(l+r)/2;
		if(Query(L,mid)<=val) l=mid+1;
		else r=mid;
	}
	return l;
}
map<pair<int,int>,int> op;
void calc(int l,int r){
	if(l==0&&r==n-1) return ;
	int minn=Query(l,r);
	int tmp=Query(0,r);
	if(tmp==minn){
		int pos=ef_right(l,r,minn);
		b[pos]=minn;
		op[{l,r}]=pos;
		vis[minn]=1;
		calc(l,pos);
	}
	else{
		int pos=ef_left(l,r,minn);
		b[pos]=minn;
		op[{l,r}]=pos;
		vis[minn]=1;
		calc(pos,r);
	}
}
std::vector<int> perm(int len) {
	n=len;
	op.clear();
	memset(b,-1,sizeof b);
	memset(vis,0,sizeof vis);
	ans.clear();
	his.clear();
    if(C>=9&&C<=10){
    	b[0]=0;
    	a[0]=1;
    	vis[1]=1;
    	for(int i=1;i<n;i++){
    		a[i]=query(0,i);
    		vis[a[i]]=1;
    		if(a[i]!=a[i-1]) b[i]=a[i-1];
		}
		int l=1;
    	for(int i=1;i<n;i++){
    		if(b[i]!=-1) continue;
    		while(vis[l]) l++;
    		b[i]=l++;
		}
		for(int i=0;i<n;i++) ans.push_back(b[i]);
	}
	else{
		int pos=ef_right(0,-1,0);
		b[pos]=0;
		calc(pos,pos);
		int be=1;
		int l=pos,r=pos;
		while(l>0||r<n-1){
			int nxt=op[{l,r}];
			if(nxt<l){
				for(int i=l-1;i>nxt;i--){
					while(vis[be]) be++;
					b[i]=be++;
				}
				l=nxt;
			}
			else{
				for(int i=r+1;i<nxt;i++){
					while(vis[be]) be++;
					b[i]=be++;
				}
				r=nxt;
			}
		}
		for(int i=0;i<n;i++) ans.push_back(b[i]);
	}
    return ans;
}
