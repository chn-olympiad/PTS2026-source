#include"perm.h"
#include<bits/stdc++.h>
#define N 30007
#define pii pair<int,int>
#define fi first
#define se second

using namespace std;

int C,f[N],vis[N];

void init(int c,int t) {C=c;}

vector<int> perm(int n){
	int l=n-2;f[n-1]=n;
	while(~l&&(f[l]=query(0,l))) l--;
	l++;
	vector<int> ans(n,-1);ans[l]=0;
	memset(vis,0,n<<2),vis[0]=1;
	vector<pii> tmp;tmp.push_back({l,0});
	int lst=f[l];
	for(int i=l+1;i<n;i++){
		int x=f[i];
		if(x!=lst) ans[i]=lst,tmp.push_back({i,lst}),vis[lst]=1;
		lst=x;
	}
	lst=query(l,n-1);
	for(int i=l-1;~i;i--){
		int x=i?query(i,n-1):n;
		if(x!=lst) ans[i]=lst,tmp.push_back({i,lst}),vis[lst]=1;
		lst=x;
	}
	vector<int> val;
	for(int i=0;i<n;i++) if(!vis[i]) val.push_back(i);
	tmp.push_back({n,0}),tmp.push_back({n,n-1}),sort(tmp.begin(),tmp.end()),reverse(val.begin(),val.end());
	int r=l;
	for(pii p:tmp){
		while(l>p.se){
			l--;
			if(ans[l]==-1) ans[l]=val.back(),val.pop_back();
		}
		while(r<p.se){
			r++;
			if(ans[r]==-1) ans[r]=val.back(),val.pop_back();
		}
	}
	return ans;
}
