#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
    return;
}
int pre[30010],nxt[30010],ans[30010];
bool vis[30010];
int Q(int l,int r){
	if(l > r) return 0;
	return query(l,r);
}
vector<int>perm(int n){
	int pos = -1;
	for(int i = 0; i < n; i++) vis[i] = 0,ans[i] = -1;
	int oo = n;
	for(int i = 0; i < n; i++){
		int res = Q(i + 1,n - 1);
		pre[i] = res;
		if(pre[i] < oo){
			vis[pre[i]] = 1;
			ans[i] = pre[i];
			oo = pre[i];
		}
		if(res == 0){
			pos = i;
			break;
		}
	}
	oo = n;
	for(int i = n - 1; i > pos; i--){
		int res = Q(0,i - 1);
		nxt[i] = res;
		if(nxt[i] < oo){
			vis[nxt[i]] = 1;
			ans[i] = nxt[i];
			oo = nxt[i];
		}
	}
	int posl = pos,posr = pos;
	for(int v = 0; v < n; v++){
		if(vis[v]) continue;
		while(posl >= 0 && ans[posl] != -1) posl--;
		while(posr < n && ans[posr] != -1) posr++;
		if(posl < 0) ans[posr] = v,vis[v] = 1;
		else if(posr >= n) ans[posl] = v,vis[v] = 1;
		else{
			if(pre[posl] < nxt[posr]) ans[posl] = v,vis[v] = 1;
			else ans[posr] = v,vis[v] = 1;
		}
	}
	vector<int>RES;
	for(int i = 0; i < n; i++) RES.push_back(ans[i]);
	return RES;
}
