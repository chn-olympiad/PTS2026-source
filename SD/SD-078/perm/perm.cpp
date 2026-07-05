#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int x[110][110];
int cc,tt;
void init(int c, int t) {
	cc=c,tt=t;
    return;
}
int nn;
int a[110];
bool bj[110];
int ans[110];
int aa[110];
bool cho[110];
void dfs(int d){
	if(d==nn){
		for(int i=0;i<d;i++) ans[i]=a[i];
		return ;
	}
	for(int i=0;i<nn;i++){
		if(cho[i]) continue;
		for(int j=0;j<i+5;j++) bj[j]=0;
		a[d]=i;
		bool c=true;
		int le=0;
		for(int j=d;j>=0;j--){
			bj[a[j]]=1;
			while(bj[le]) le++;
			if(x[j][d]!=le){
				c=false;
				break;
			}
		}
		if(c){
			cho[i]=1;
			dfs(d+1);
			cho[i]=0;
		}
	}
}
std::vector<int> perm(int n) {
	nn=n;
    for(int i=0;i<n;i++){
    	for(int len=n;len>=1;len--){
    		int l=i,r=len+i-1;
    		if(r>=n) continue;
    		x[l][r]=query(l,r);
		}
	}
	dfs(0);
	std::vector<int> vt;
	for(int i=0;i<n;i++) vt.push_back(ans[i]);
	return vt;
}
