#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=5e4+5;
using ll=long long;
int n;

void init(int c,int t){
	
}
unordered_map<ll,int>um;
inline ll gid(int x,int y){
	return 1ll*x*N+y;
}
int ret[2][N];
int ask(int l,int r){
	if(l==0&&r==n-1)return n;
	int pt,id;
	if(l==0){
		pt=0,id=r;
	}
	else pt=1,id=l;
	if(ret[pt][id]!=-1)return ret[pt][id];
	return ret[pt][id]=query(l,r);
}
int find0(){
	int r=n-1;
	while(r>=0&&ask(0,r))r--;
	return r+1;
}
int mus[N],p[N];
bool vis[N];
vector<int>rea;
void addpos(int x){
	if(mus[x]==-1){
		rea.push_back(x);
	}
}
inline void expd(int &l,int &r,int nl,int nr){
	while(l>nl)addpos(--l);
	while(r<nr)addpos(++r);
}
vector<int> perm(int _n){
	rea.clear();
	n=_n;
	for(int i=0;i<n;i++)ret[0][i]=ret[1][i]=-1;
	for(int i=0;i<n;i++)vis[i]=0,mus[i]=p[i]=-1;
	int pos=find0();
	int las=ask(0,pos);
	p[0]=pos;
	mus[pos]=0;
	for(int i=pos+1;i<n;i++){
		int cur=ask(0,i);
		if(cur!=las){
			mus[i]=las;
			p[las]=i;
			vis[las]=1;
		}
		las=cur;
	}
	las=ask(pos,n-1);
	for(int i=pos-1;i>=0;i--){
		int cur=ask(i,n-1);
		if(cur!=las){
			mus[i]=las;
			p[las]=i;
			vis[las]=1;
		}
		las=cur;
	}
	int l=pos,r=pos;
	for(int i=1;i<n;i++){
		if(p[i]==-1){
			mus[rea.back()]=i;
			rea.pop_back();
		}
		else{
			int nl=min(l,p[i]),nr=max(r,p[i]);
			expd(l,r,nl,nr);
		}		
	}
	vector<int>pt(n);
	for(int i=0;i<n;i++)pt[i]=mus[i];
	
	return pt;
}