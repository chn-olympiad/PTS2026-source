#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

const int N=1e5+10;
typedef vector<int> arr; 
map < int , map < int , int > > p;
void init(int c, int t) {
    return;
}
inline int ask(int l,int r){
	if(p[l][r]) return p[l][r];
	return p[l][r]=query(l-1,r-1)+1;
}
inline bool chk(int l,int r){return p[l][r];}
int stk[N],top,flag[N],fa[N],rev[N];arr ans;
mt19937 rnd(time(0));

int root(int x){return x==fa[x]?x:fa[x]=root(fa[x]);}
inline void merge(int x,int y){fa[root(x)]=root(y);}

arr perm(int n) {
	p.clear();ans.clear();ans.resize(n+1);
	int l=1,r=n,res=0;
	for(int i=1;i<=n;++i) flag[i]=0,fa[i]=i,rev[i]=i;
	while(l<=r){
		int mid=(l+r)>>1;
		if(ask(1,mid)>1){res=mid;r=mid-1;}
		else l=mid+1;
	}
	l=r=res;int now=2;
	ans[res]=1;flag[1]=1;rev[res]=res+1;merge(res,res+1); 
	while(now<=n){
		int op=0;
		if(chk(1,r)){
			op=(ask(1,r)<=now);
		}else if(chk(l,n)){
			op=(ask(l,n)>now);
		}else {
			int P=rnd()&1;
			if(P) op=(ask(1,r)<=now);
			else op=(ask(l,n)>now);
		}
		if(op){
			int pos=l,lasnow=now;
			while(ask(l,++r)<=now);
			ans[r]=now;now=ask(l,r);rev[r]=r+1;merge(r,r+1);
			for(int i=lasnow+1;i<now;++i){
				pos=rev[root(pos)];ans[pos]=i;merge(pos,pos+1);rev[pos]=pos+1;
			}
		}else {
			int lasnow=now;
			while(ask(--l,r)<=now);
			ans[l]=now;now=ask(l,r);rev[l]=l+1;merge(l,l+1); 
			int pos=l;
			for(int i=lasnow+1;i<now;++i){
				pos=rev[root(pos)];ans[pos]=i;merge(pos,pos+1);rev[pos]=pos+1;
			}
		}
	}
	arr R;R.resize(n);
	for(int i=1;i<=n;++i) R[i-1]=ans[i]-1;
	return R;
}