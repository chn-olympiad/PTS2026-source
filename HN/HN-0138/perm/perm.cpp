#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
ll n,id,top;
ll a[30005],s[30005];
bool vis[30005];
unordered_map<ll,ll> t[30005];

void init(int c,int t){
	id = c;
	return;
}

inline ll Query(ll l,ll r){
	// cout << "[NOTE]:I'll query [" << l << "," << r << "]\n";
	ll ans = 0;
	if(t[l - 1].count(r - 1)) ans = t[l - 1][r - 1];
	else{
		ans = query(l - 1,r - 1);
		t[l - 1][r - 1] = ans;
	}
	// cout << "[NOTE]:It returned " << ans << "\n";
	return ans;
}

vector<int> perm(int len){
	n = len;
	for(int i = 0;i <= n + 1;i++) a[i] = -1,vis[i] = 0,t[i].clear();
	top = 0;
	ll l = 0,r = n + 1;
	while(l + 1 < r){
		ll mid = (l + r) / 2;
		if(Query(1,mid) > 0) r = mid;
		else l = mid;
	}
	vis[0] = 1;
	a[r] = 0;
	ll L = r,R = r;
	for(int i = 1;i < n;){
		// cout << "Find " << i << "\n";
		if(Query(1,R) > i){
			l = 0,r = L;
			while(l + 1 < r){
				ll mid = (l + r) / 2;
				if(Query(mid,R) > i) l = mid;
				else r = mid;
			}
			a[l] = i;
			for(int i = l + 1;i <= L - 1;i++){
				s[++top] = i;
			}
			L = l;
			vis[i] = 1;
			// cout << "Find!" << L << "\n";
		}else if(Query(L,n) > i){
			l = R,r = n + 1;
			while(l + 1 < r){
				ll mid = (l + r) / 2;
				if(Query(L,mid) > i) r = mid;
				else l = mid;
			}
			a[r] = i;
			for(int i = R + 1;i <= r - 1;i++){
				s[++top] = i;
			}
			R = r;
			vis[i] = 1;
			// cout << "Find!" << R << "\n";
		}
		ll x = Query(L,R);
		for(int j = i + 1;j < x;j++){
			if(top < 1) break;
			a[s[top--]] = j;
		}
		i = max(i + 1ll,x);
	}
	ll TOP = 0;
	for(int i = 1;i <= n;i++){
		while(TOP < n && vis[TOP] == 1) TOP++;
		if(TOP == n) break;
		if(a[i] == -1){
			a[i] = TOP;
			vis[TOP] = 1;
		}
	}
	vector<int> ans(n);
	// cout << "My answer is ";
	for(int i = 1;i <= n;i++){
		ans[i - 1] = a[i];
		// cout << a[i] << " ";
	}
	// cout << "\n";
	return ans;
}