#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int h[1000005], q, idx = 1, C;
unordered_map<int, int> mp[100005];
vector<int> ans;
void init(int c, int t) {
	C = c;
    return;
}
//void query(int l, int r)
//{
//	cout << l << ' ' << r << "?\n";
//	return;
//}
int qry(int l, int r)
{
	int Q;
	if(mp[l].find(r) != mp[l].end()) return mp[l][r];
	Q = query(l, r);
	mp[l][r] = Q;
	return Q;
}
bool vis[100005];
std::vector<int> perm(int n) {
	for(int i = 0; i < n; i++)
		mp[i].clear();
//	cin >> n;
	int k = 10;
	int l = -1, r = -1;
	for(int i = 0; i < n; i++)
		ans.push_back(-1);
	if(C == 9 || C == 10)
	{
		l = r = 0;
		ans[0] = 0;
	}
	else
	{
		int k = 0;
		for(int i = 18; i >= 0; i--)
		{
			if(k+(1<<i) >= n) continue;
			q = qry(0, k+(1<<i));
			if(!q) k += (1<<i);
		}
		ans[k+1] = 0;
		l = r = k+1;
	}
//	cout << l << ' ' << r << "XXX";
	if(C != 13 && C != 14)
{	
	while(l != 0 || r != n-1)
	{
//		int lp = 0, rp = 0;
//		for(int i = 18; i >= 0; i--)
//		{
//			int l2 = l-(lp+(1<<i));
//			if(l2 < 0) continue;
//			q = qry(l2, r);
//			if(q == idx) lp += (1<<i);
//		}
		q = qry(0, r);
		if(q == idx)
		{
			int pr = r+1;
			while(qry(l, pr) == idx) pr++;
			ans[pr] = idx;
			idx  = qry(l, pr);
			r = pr;
		}
		else
		{
			int pl = l-1;
			while(qry(pl, r) == idx) pl--;
			ans[pl] = idx;
			idx  = qry(pl, r);
			l = pl;
		}
	}
	for(int i = 0; i < n; i++)
		vis[i] = 0; 
	for(auto i:ans)
		if(i != -1)
			vis[i] = 1;
	int p1 = 0;
	for(auto &i:ans)
		if(i == -1)
		{
			while(vis[p1]) p1++;
			i = p1;
			p1++;
		}
    return ans;
}
	while(l != 0 || r != n-1)
	{
		int lp = 0, rp = 0;
		for(int i = 18; i >= 0; i--)
		{
			int l2 = l-(lp+(1<<i));
			if(l2 < 0) continue;
			q = qry(l2, r);
			if(q == idx) lp += (1<<i);
		}
		if(l-lp != 0)
		{ 
			q = qry(l-lp-1, r);
//			cout << "!\n";
			ans[l-lp-1] = idx;
			idx = q;
			l = l-lp-1;
			continue;
		}
		for(int i = 18; i >= 0; i--)
		{
			int r2 = r+(rp+(1<<i));
			if(r2 >= n) continue;
			q = qry(l, r2);
			if(q == idx) rp += (1<<i);
		}
		
		if(r+rp+1 != n)
		{ 
			q = qry(l, r+rp+1);
//			cout << "!!\n";
			ans[r+rp+1] = idx;
			idx = q;
			r = r+rp+1;
		}
	}
	for(int i = 0; i < n; i++)
		vis[i] = 0; 
	for(auto i:ans)
		if(i != -1)
			vis[i] = 1;
	int p1 = 0;
	for(auto &i:ans)
		if(i == -1)
		{
			while(vis[p1]) p1++;
			i = p1;
			p1++;
		}
    return ans; 
}
//signed main()
//{
//	int c, t;
//	cin >> c >> t;
//	init(c, t);
//	while(t--)
//	{
//		int n;
//		cin >> n;
//		perm(n);
//		for(auto i:ans)
//			cout << i << ' ';
//		cout << "!\n"; 
//	}
//} 
