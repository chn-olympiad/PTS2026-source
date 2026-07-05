#include <bits/stdc++.h>
#include "perm.h"

using namespace std;
const int N=30005;

void init(int c,int t){
	return;
}

int mex[N],a[N];
bool vis[N];

vector<int> perm(int n){
	for(int i=0;i<n;++i) mex[i]=query(0,i);
	memset(vis,false,sizeof(vis));
	a[0]=0;
	for(int i=1;i<n;++i)
		if(mex[i]^mex[i-1]) vis[a[i]=mex[i-1]]=true;
	int p=1;
	for(int i=1;i<n;++i)
		if(!vis[i]){
			while(a[p]) p++;
			a[p]=i;
		}
	vector<int> res;
	for(int i=0;i<n;++i) res.push_back(a[i]);
	return res;
}

