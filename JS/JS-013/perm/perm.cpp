#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
	return;
}
int N, cl[30005], cr[30005], ans[30005], vis[30005];
int Qry(int l, int r){
	if(!l&&r==N-1)return N;
	int t=query(l,r);
	if(r==N-1)cl[l]=t;
	if(!l)cr[r]=t;
	return t;
}
vector<int> perm(int n) {
	memset(ans,-1,sizeof ans);
	memset(vis,-1,sizeof vis);
	N=n;
	int p=0;
	while(Qry(p,n-1))p++;
	p--;
	ans[p]=0;
	for(int i=p; i<n; i++)cr[i]=Qry(0,i);
	for(int i=p; i; i--)if(cl[i]!=cl[i-1])ans[i-1]=cl[i];
	for(int i=p+1; i<=n; i++)if(cr[i]!=cr[i-1])ans[i]=cr[i-1];
	for(int i=0; i<n; i++)if(ans[i]!=-1)vis[ans[i]]=i;
	int l=p, r=p;
	set <int> pos;
	for(int i=1; i<n; i++){
		if(vis[i]==-1){
			ans[*pos.begin()]=i;
			pos.erase(*pos.begin());
		}
		else{
			while(l>vis[i]){
				l--;
				if(ans[l]==-1)pos.insert(l);
			}
			while(r<vis[i]){
				r++;
				if(ans[r]==-1)pos.insert(r);
			}
		}
	}
	vector <int> anss;
	for(int i=0; i<n; i++)anss.push_back(ans[i]);
	return anss;
}
