#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int vis[30005],id[30005],ans[30005];
vector<int>perm(int n){
	memset(ans,0,sizeof(ans));
	memset(vis,0,sizeof(vis));
	memset(id,0,sizeof(id));
	int lans=0;
	for(int i=1;i<=n;i++){
		int x=query(1,i);
		if(x!=lans){
			ans[i]=lans;
			vis[lans]=1;
			id[i]=1;
		}
		lans=x;
	}
	lans=0;
	for(int i=n;i>=1;i--){
		int x=query(i,n);
		if(x!=lans){
			ans[i]=lans;
			vis[lans]=1;
			id[i]=1;
		}
		lans=x;
	}
	int tot=0;
	for(int i=1;i<=n;i++){
		while(vis[tot]) tot++;
		if(!id[i]) ans[i]=tot++;
	}
	vector<int>res;
	for(int i=1;i<=n;i++) res.push_back(ans[i]);
	return res;
}
void init(int c,int t){
	return;
}
/*
*/
