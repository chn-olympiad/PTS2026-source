#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef pair<int, int> pii;
#define mk_p make_pair
#define F first
#define S second

int C;

void init(int c, int t){C = c;}

priority_queue<int, vector<int>, greater<int>> q;

map<pii, int> mp;
int qry(int l, int r){
	if(mp.find(mk_p(l, r)) == mp.end()){
		const int ans = query(l, r);
		mp.insert(mk_p(mk_p(l, r), ans));
		return ans;
	}
	return mp[mk_p(l, r)];
}
vector<int> solve(int n){
	int l = 0, r = n - 1;
	while(l < r){
		const int mid = l + r >> 1;
		if(qry(0, mid) > 0) r = mid;
		else l = mid + 1;
	}
	vector<int> ans(n);
	for(int i = 0; i < n; i++) ans[i] = -1;
	ans[l] = 0;
	for(int i = 1; i < n; i++) q.push(i);
	while(!q.empty()){
		int i = q.top(); q.pop();
		if(qry(0, r) > i){
			int ql = 0, qr = l - 1;
			while(ql < qr){
				const int mid = ql + qr + 1 >> 1;
				if(qry(mid, r) > i) ql = mid;
				else qr = mid - 1;
			}
			const int lim = qry(ql, r) - 1;
			for(int j = ql + 1; j < r && !q.empty() && q.top() <= lim; q.pop()){
				const int x = q.top();
				while(ans[j] >= 0) j++;
				ans[j] = x;
			}
			l = ql;
			ans[ql] = i;
		}
		else if(qry(l, n - 1) > i){
			int ql = r + 1, qr = n - 1;
			while(ql < qr){
				const int mid = ql + qr >> 1;
				if(qry(l, mid) > i) qr = mid;
				else ql = mid + 1;
			}
			const int lim = qry(l, qr) - 1;
			for(int j = qr - 1; j > l && !q.empty() && q.top() <= lim; q.pop()){
				const int x = q.top();
				while(ans[j] >= 0) j--;
				ans[j] = x;
			}
			r = qr;
			ans[qr] = i;
		}
		else break;
	}
	for(int i = 0; i < n; i++)
		if(ans[i] < 0){
			ans[i] = q.top();
			q.pop();
		}
	mp.clear();
	q = priority_queue<int, vector<int>, greater<int>>();
	return ans;
}

int res[30005];
set<int> s;
vector<int> solve1(int n){
	vector<int> ans(n);
	for(int i = 1; i < n; i++) ans[i] = -1;
	for(int i = 0; i < n; i++) res[i] = query(0, i);
	for(int i = 1; i < n; i++) s.insert(i);
	for(int i = 1; i < n; i++){
		if(res[i] > res[i - 1]){
			ans[i] = res[i - 1];
			int t = i - 1;
			s.erase(s.find(res[i - 1]));
			while(!s.empty() && *s.begin() != res[i]){
				while(ans[t] >= 0) t--;
				ans[t] = *s.begin();
				s.erase(s.begin());
			}
		}
	}
	s.clear();
	for(int i = 0; i < n; i++) res[i] = 0;
	return ans;
}

vector<int> solve2(int n){
	int l = 0, r = n - 1;
	vector<int> ans(n);
	while(l < r){
		const int mid = l + r >> 1;
		if(query(0, mid) > 0) r = mid;
		else l = mid + 1;
	}
	ans[l] = 0;
	for(int i = 1; i < n; i++){
		if(!l){
			for(int j = r + 1; j < n; j++)
				ans[j] = j;
			break;
		}
		else if(r == n - 1){
			for(int j = l - 1; ~j; j--)
				ans[j] = r - j;
			break;
		}
		else if(query(l, r + 1) == i)
			ans[--l] = i;
		else ans[++r] = i;
	}
	return ans;
}

vector<int> perm(int n){
	if(C == 9 || C == 10) return solve1(n);
	if(C == 11 || C == 12) return solve2(n);
	return solve(n);
}