#include "perm.h"
#include<bits/stdc++.h>

using namespace std;
const int N=3e4+5;
int NOWC=0;

map<int,bool> vis;

void init(int c, int t) {
	NOWC=c;
    return;
}

vector<int> solveb(int n){
	vector<int> ans(n);
	int i,now;
	for(i=n-1,now=query(0,n-2);!vis[now] and i>=0;){
		vis[now]=1;
		ans[i]=now;
		i--;
		if(now==0) break;
		if(i-1>=0) now=query(0,i-1);
		else break;
	}
	int limi=i;
	for(i=0,now=query(1,n-1);!vis[now] and i<=limi;){
		vis[now]=1;
		ans[i]=now;
		i++;
		if(i+1<=min(n-1,limi))now=query(i+1,n-1);
		else break;
	}
	for(int j=1;j<=n-1;j++) {
		if(!vis[j]) {
			ans[i]=j;break;
		}
	}
	return ans;
}

int least[N];bool is[N];

vector<int> solve(int n){
	vector<int> ans(n); 
	vis.clear();
	memset(least,0,sizeof least);
	memset(is,0,sizeof is);
	for(int i=n-1,now=query(0,n-2);i>=0;i--){
		if(!vis[now]){
			vis[now]=1;
			ans[i]=now;
			is[i]=1;
			if(now==0) break;
		}
		else least[i]=now;
		if(i-2>=0) now=query(0,i-2);
		else break;
	}
	for(int i=0,now=query(1,n-1);i<n;i++){
		if(!vis[now]){
			vis[now]=1;
			ans[i]=now;
			is[i]=1;
			if(now==0) break;
		}
		else least[i]=max(now,least[i]);
		if(i+2<=n-1)now=query(i+2,n-1);
		else break;
	}
	int cnt=1;
	for(int i=n-1;i>=0;i--){
		if(!is[i]){
			while(vis[least[i]+cnt] and least[i]+cnt<n) cnt++;
			ans[i]=least[i]+cnt;vis[least[i]+cnt]=1;cnt=1;
		}
	}
	return ans;
}

vector<int> perm(int n) {
	if(NOWC==11 or NOWC==12){
		return solveb(n);
	}
	else return solve(n);
}
