#include "perm.h"
#include <queue>
#include <algorithm>
int tscc;
void init(int c, int t){
	tscc = c;
	return;
}

using std::vector;
using std::priority_queue;
using std::pair;
using std::min;
using std::max;
std::vector<int> solveA(int n){
	vector<int> L(n,0), ans(n,0), vis(n,0);
	for(int i=0;i<n;i++) L[i] = query(0,i);

	ans[0]=0; vis[0]=1;
	int cur = 0;
	for(int i=1;i<n;i++){
		if(L[i]==L[i-1])continue;
		ans[i]=L[i-1], vis[L[i-1]]=1;
	}
	for(int i=1;i<n;i++){
		if(L[i]!=L[i-1])continue;
		while(cur<n && vis[cur])cur++;
		ans[i] = cur; vis[cur] = 1;
	}
	return ans;
}

struct node{
	int l,r,id;
	bool operator<(const node &b)const{
		return l==b.l ? r<b.r : l<b.l;
	}
};

std::vector<int> perm(int n) {
	if(tscc == 9 || tscc == 10) return solveA(n);
	vector<int> L(n,0), R(n,0), ans(n,0);
	int ZeroPos = 0;
	for(int i=n-1;i>=0;i--){
		L[i] = query(0,i);
		if(L[i] == 0){
			ZeroPos = i+1;
			break;
		}
	}
	for(int i=0;i<=ZeroPos;i++){
		R[i] = query(i,n-1);
	}
	for(int i=1;i<n;i++){
		if(L[i] != L[i-1])ans[i] = L[i-1];
	}
	for(int i=0;i<n-1;i++){
		if(R[i] != R[i+1])ans[i] = R[i+1];
	}
	auto check = [&](){
		for(int i=0;i<n;i++){
			if(i!=ZeroPos && !ans[i])return false;
		}
		return true;
	};
	if(check())return ans; // Special Case B satisfies.
	vector<node> a(n);
	for(int i=0;i<n;i++)a[i] = {0,n-1,i};
	a[0] = {ZeroPos, ZeroPos,0};
	for(int i=0;i<n;i++){
		if(ans[i])a[ans[i]] = {i,i,ans[i]};
	}

	for(int i=ZeroPos;i<n;i++){
		if(i==0 || L[i] == L[i-1])continue;
		for(int j=L[i-1]+1;j<L[i];j++){
			a[j].r = min(a[j].r, i-1);
		}
	}

	for(int i=ZeroPos;i>=0;i--){
		if(i==n-1 || R[i] == R[i+1])continue;
		for(int j=R[i+1]+1;j<R[i];j++){
			a[j].l = max(a[j].l, i+1);
		}
	}

	sort(a.begin(),a.end());
	int cur = 0;
	using pii = pair<int,int>; // (Right, id)
	priority_queue<pii,vector<pii>,std::greater<pii>> q;
	for(int i=0;i<n;i++){
		while(cur<n && a[cur].l<=i){
			q.push({a[cur].r, a[cur].id});
			cur++;
		}
		if(q.empty())continue;
		ans[i] = q.top().second;
		q.pop();
	}
	return ans;
}