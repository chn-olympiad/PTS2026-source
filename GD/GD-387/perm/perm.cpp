#include "perm.h"
#include<cstdio>
#include<iostream>
#include<vector>
using namespace std;
const int N=3e4+5;
int C,T,q[105][105];
bool bj[N],p;
vector<int> a;
vector<int> b,c,pos; 
void pre(int n){
	a.clear();
	b.clear();
	c.clear();
	pos.clear();
	while(n--) a.push_back(-1);
	for(int i=0;i<n;i++) bj[i]=0;
	return;
}
void init(int c,int t){
	C=c,T=t;
	return;
}
int chk(vector<int> x,int n){
	vector<bool> bz(n);
	for(int i:x) bz[i]=1;
	for(int i=0;i<n;i++) if(!bz[i]) return i;
	return 0;
}
bool chck(int x,int y,int n){
	for(int i=0;i<=x;i++) for(int j=x;j<n;j++) if(q[i][j]==y) return 0;
	for(int i=0;i<x;i++) if(chk(vector<int>(c.begin()+i,c.begin()+x+1),n)!=q[i][x]) return 0;
	return 1;
}
void dfs(int x,int y,int n){
	if(p) return;
	if(x>=y){
		a=c,p=1;
		return;
	}
	for(int i:b){
		if(bj[i]) continue;
		c[pos[x]]=i;
		if(chck(pos[x],i,n)) bj[i]=1,dfs(x+1,y,n),bj[i]=0;
	}
	return;
}
vector<int> perm(int n){
	pre(n);
	if(C<=3){
		for(int i=0;i<n;i++) for(int j=i;j<n;j++) q[i][j]=query(i,j);
		for(int i=0;i<n-1;i++) for(int j=i+1;j<n;j++){
			if(q[i][j]>q[i][j-1]) a[j]=q[i][j-1];
			if(q[i][j]>q[i+1][j]) a[i]=q[i+1][j];
		}
		for(int i=0;i<n;i++){
			if(a[i]<0) pos.push_back(i);
			else bj[a[i]]=1;
		}
		for(int i=0;i<n;i++) if(!bj[i]) b.push_back(i);
		c=a;
		p=0;
		dfs(0,pos.size(),n);
		return a;
	}
	for(int i=0;i<n;i++) a[i]=i;
	return a;
}
