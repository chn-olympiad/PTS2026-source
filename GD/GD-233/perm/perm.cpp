#include<bits/stdc++.h>
#include "perm.h"
#define fi first
#define se second
#define pb push_back
#define pii pair<int, int>
#define ll long long
using namespace std;

const int maxn = 3e4 + 5;
int pre[maxn], suf[maxn], n, p[maxn], tot;
bool vis[maxn];
pii tmp[maxn];

void init(int c, int t){}

int q_pre(int x){
	if(x >= n - 1) return 0;
	return query(x + 1, n - 1);
}

int q_suf(int x){
	if(x <= 0) return 0;
	return query(0, x - 1);
}

vector<int> perm(int n){
	::n = n;
	int P = 0;
	for(int i = 0; i < n; i++){
		pre[i] = q_pre(i);
		if(pre[i] == 0){
			P = i;
			break;
		}
	}
	for(int i = P + 1; i < n; i++){
		suf[i] = q_suf(i);
	}
	for(int i = 0; i < n; i++) vis[i] = 0;
	tot = 0;
	for(int i = 0; i <= P; i++){
		if(i == 0 || (i != 0 && pre[i] != pre[i - 1])){
			p[i] = pre[i];
			vis[p[i]] = 1;
		}else{
			tmp[++tot] = {pre[i], i};
		}
	}
	for(int i = P + 1; i < n; i++){
		if(i == n - 1 || suf[i] != suf[i + 1]){
			p[i] = suf[i];
			vis[p[i]] = 1;
		}else{
			tmp[++tot] = {suf[i], i};
		}
	}
	sort(tmp + 1, tmp + tot + 1, greater<pii>());
	int j = n - 1;
	for(int i = 1; i <= tot; i++){
		while(vis[j]) j--;
		p[tmp[i].se] = j;
		vis[j] = 1;
	}
	vector<int> ans; for(int i = 0; i < n; i++) ans.pb(p[i]);
	return ans;
}
