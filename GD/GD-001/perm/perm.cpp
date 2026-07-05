#include "perm.h"
#include <bits/stdc++.h>
#define ll int
#define LL long long
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
using namespace std;
const ll maxn = 3e4 + 10;

void init(ll c, ll t) {
	
}

ll p[maxn], q[maxn], stk[maxn], top;

vector <ll> perm(ll n) {
	for(ll i = 0; i < n; i++) p[i] = q[i] = -1;
	ll now = n;
	for(ll i = 1; i < n; i++) {
		ll t = query(i, n - 1);
		if(t < now) {
			p[i - 1] = t, q[t] = i - 1;
			now = t;
			if(t == 0) break;
		}
	}
	if(now) p[n - 1] = 0, q[0] = n - 1;
	now = n;
	for(ll i = n - 2; i >= q[0]; i--) {
		ll t = query(0, i);
		if(t < now) {
			p[i + 1] = t, q[t] = i + 1;
			now = t;
		}
	}
	top = 0;
	for(ll i = 0, l = q[0], r = q[0]; i < n; i++)
		if(q[i] == -1) {
			p[stk[top]] = i, q[i] = stk[top--];
		} else {
			while(l > q[i])
				if(p[--l] == -1) stk[++top] = l;
			while(r < q[i])
				if(p[++r] == -1) stk[++top] = r;
		}
	vector <ll> res(n);
	for(ll i = 0; i < n; i++) res[i] = p[i];
	return res;
}
