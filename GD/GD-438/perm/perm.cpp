#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4 + 5; 
int C,T;
void init(int c,int t) {}
map<pair<int,int>,int> mp;
vector<int> ans;
queue<int> rst;
int now,nxt,ql,qr,p[N];
int get0(int l,int r) {
	int mid = (l + r) / 2;
	if(mp.find({l,mid}) == mp.end())  mp[{l,mid}] = query(l,mid);
	if(mp[{l,mid}] != 0)  return l == mid ? l : get0(l,mid);
	else  return r == mid + 1 ? r : get0(mid + 1,r);
}
int getl(int l,int r,int x) {
	int mid = (l + r) / 2;
	if(mp.find({mid + 1,qr}) == mp.end())  mp[{mid + 1,qr}] = query(mid + 1,qr);
	if(mp[{mid + 1,qr}] != x)  return r == mid + 1 ? r : getl(mid + 1,r,x);
	else  return l == mid ? l : getl(l,mid,x);
}
int getr(int l,int r,int x) {
	int mid = (l + r) / 2;
	if(mp.find({ql,mid}) == mp.end())  mp[{ql,mid}] = query(ql,mid);
	if(mp[{ql,mid}] != x)  return l == mid ? l : getr(l,mid,x);
	else  return r == mid + 1 ? r : getr(mid + 1,r,x); 
}
vector<int> perm(int n) {
	mp.clear(),now = 0,nxt = 1;
	mp[{0,n - 1}] = n;
	p[0] = ql = qr = get0(0,n - 1);
	while(nxt < n) {
		if(mp.find({0,qr}) == mp.end())  mp[{0,qr}] = query(0,qr);
		if(mp[{0,qr}] > nxt)  {
			p[nxt] = getl(0,ql - 1,nxt);
			for(int i = p[nxt] + 1;i <= min(p[now],ql) - 1;i++)  rst.push(i);
			ql = p[now = nxt];
			if(mp.find({ql,qr}) == mp.end())  mp[{ql,qr}] = query(ql,qr);
			nxt = mp[{ql,qr}];
			for(int i = now + 1;i <= nxt - 1;i++) {
				p[i] = rst.front();
				rst.pop();
			}
		}
		else {
			p[nxt] = getr(qr + 1,n - 1,nxt);
			for(int i = max(p[now],qr) + 1;i <= p[nxt] - 1;i++)  rst.push(i);
			qr = p[now = nxt];
			if(mp.find({ql,qr}) == mp.end())  mp[{ql,qr}] = query(ql,qr);
			nxt = mp[{ql,qr}];
			for(int i = now + 1;i <= nxt - 1;i++) {
				p[i] = rst.front();
				rst.pop();
			}
		}
	}
	ans.resize(n);
	for(int i = 0;i <= n - 1;i++)  ans[p[i]] = i;
	return ans;
}
