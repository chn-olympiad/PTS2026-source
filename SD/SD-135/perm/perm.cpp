#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
void init(int c, int t) {
	return;
}
int vis[30010];
int ans[30010];
int nxt[30010];
int qu(int l,int r){
	return query(l-1,r-1);
}
int gt(int x){
	if(vis[x]==0)	return x;
	return nxt[x]=gt(nxt[x]);
}
vector<int> perm(int n){
	for(int i=0;i<=n;i++){
		vis[i]=0;
		ans[i]=-1;
		nxt[i]=0;
	}
	int lst=-1;
	int k=n-1;
	for(int i=1;i<=n-1;i++){
		int fw=qu(i+1,n);
		if(fw!=lst){
			lst=fw;
			ans[i]=fw;
			vis[fw]=1;
		}
		if(fw==0){
			k=i;
			break;
		}
	}
	lst=-1;
	for(int i=n;i>k;i--){
		int fw=qu(1,i-1);
		if(fw!=lst){
			lst=fw;
			ans[i]=fw;
			vis[fw]=1;
		}
		if(fw==0){
			break;
		}
	}
	int y=0;
	for(int i=n-1;i>=0;i--){
		nxt[i]=y;
		if(vis[i]==0){
			y=i;
		}
	}
	for(int i=1;i<=k;i++){
		if(ans[i]==-1){
			int now=gt(ans[i-1]+1);
			ans[i]=now;
			vis[now]=1;
		}
	}
	for(int i=n;i>=k;i--){
		if(ans[i]==-1){
			int now=gt(ans[i+1]+1);
			ans[i]=now;
			vis[now]=1;
		}
	}
	vector<int> b;
	for(int i=1;i<=n;i++){
		b.push_back(ans[i]); 
	}
	return b;
}
