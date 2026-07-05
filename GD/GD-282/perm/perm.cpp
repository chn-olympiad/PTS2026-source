#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 3e4 + 5;
int p[N],p2[N],val[N],pre[N],suf[N];
vector<int> tmp,ans;
bool vis[N];
void init(int c,int t){}
bool cmp(int x,int y){
	return max(pre[x],suf[x]) > max(pre[y],suf[y]);
}
vector<int> perm(int n){
	for(int i = 0;i < n;i++)vis[i] = false,p[i] = -1;
	int l = 0,r = n - 1,lmin = 1e9,rmin = 1e9;
	while(l <= r){
		if(lmin <= rmin){
			r--;
			int x = query(0,r);
			if(x != rmin)p[r + 1] = x,rmin = x,vis[x] = true;
		}else{
			l++;
			int x = query(l,n - 1);
			if(x != lmin)p[l - 1] = x,lmin = x,vis[x] = true;
		}
	}
	tmp.clear();
	for(int i = 0;i < n;i++){
		if(!vis[i])tmp.push_back(i);
	}
	pre[0] = p[0];
	for(int i = 1;i < n;i++){
		if(~p[i])pre[i] = min(pre[i - 1],p[i]);
		else pre[i] = pre[i - 1];
	}
	suf[n - 1] = p[n - 1];
	for(int i = n - 2;~i;i--){
		if(~p[i])suf[i] = min(suf[i + 1],p[i]);
		else suf[i] = suf[i + 1]; 
	}
	int cnt = 0;
	for(int i = 0;i < n;i++){
		if(p[i] == -1)p2[++cnt] = i;
	}
	sort(p2 + 1,p2 + cnt + 1,cmp);
	for(int i = 1;i <= cnt;i++)p[p2[i]] = tmp.back(),tmp.pop_back();
	ans.clear();
	for(int i = 0;i < n;i++)ans.push_back(p[i]);
	return ans;
}
