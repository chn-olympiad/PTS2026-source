//hywhywhywhywhywhyw
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int n;
int u[30005];
int c,t;
void init(int c,int t){
	freopen("prem.in","r",stdin);
	freopen("prem.out","w",stdout);
	cin >> c >> t;
	cin >> n;
	for(int i = 1;i <= n;i ++){
		cin >> u[i];
	}
	return;
}
int p[30005];
vector<int> perm(int n){
	for(int i = 1;i <= n;i ++)p[i] = -2;
	vector <int> ans;
	queue <int> lo;
	int l = 0,r = n + 1;
	while(l + 1 != r){
		int mid = l + r >> 1;
		if(query(1,mid)){
			r = mid;
		}
		else{
			l = mid;
		}
	}
	l = r;
	p[r] = 0;
	for(int i = 1;i < n;i ++){
		if(query(l,r) > i){
			for(int i = l;i <= r;i ++){
				if(p[i] == -2)p[i] = -1;
			}
			lo.push(i);
			continue;
		}
		if(query(l,n) != i){
			int ll = r,rr = n + 1;
			while(ll + 1 != rr){
				int mm = ll + rr >> 1;
				if(query(l,mm) > i)rr = mm;
				else ll = mm;
			}
			p[rr] = i;
			r = rr;
		}
		else{
			int ll = 0,rr = l;
			while(ll + 1 != rr){
				int mm = ll + rr >> 1;
				if(query(mm,r) > i)ll = mm;
				else rr = mm;
			}
			p[ll] = i;
			l = ll;
		}
	}
	for(int i = 1;i <= n;i ++){
		if(p[i] == -1){
			p[i] = lo.front();lo.pop();
		}
		ans.push_back(p[i]);
	}
	return ans;
}

