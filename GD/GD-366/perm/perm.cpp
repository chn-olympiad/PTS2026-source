#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
using ll = long long;
void init(int,int){}
const int maxn = 30010;
map<array<int,2>,int> mp;
vector<int> ans;
set<int> s;
int v1[maxn],v2[maxn],val,n;
int myqry(int l,int r){
//	cout << l << ' ' << r << "a\n";
	if(l == 0 && r == n - 1)return n;
	if(mp.find({l,r}) != mp.end())return mp[{l,r}];
	if(v1[0] != -1 && v2[0] != -1 && (l > v1[0] || r < v1[0]))return mp[{l,r}] = 0;
	auto t = s.lower_bound(l);
	if(t != s.end() && *t <= r)return mp[{l,r}] = query(l,r);
	int el = 0,er = val;
	while(er - el > 1){
		int mid = (el + er) >> 1;
		if(l <= v1[mid] && v2[mid] <= r)el = mid;
		else er = mid;
	}
//	cout << l << ' ' << r << ' ' << el << "my calc\n";
	return mp[{l,r}] = el;
}
vector<int> perm(int inn){
	n = inn;
	mp.clear(); 
	val = 0;
	ans.resize(n,-1);
	int l = 0,r = n - 1;
	s.clear();
	for(int i = 0;i < n;i++){
		s.insert(i);
		v1[i] = v2[i] = -1;
	}
	while(l < r){
		int mid = (l + r) >> 1;
		if(myqry(0,mid) > 0)r = mid;
		else l = mid + 1;
	}
	s.erase(l);
	val = 1;
	ans[l] = 0;
	int tl = l,tr = l;
	v1[0] = v2[0] = l;
	while(val < n - 1){
//		cout << val << '\n';
		if(myqry(0,tr) > val){
			int l = 0,r = tl;
			while(r - l > 1){
				int mid = (l + r) >> 1;
				if(myqry(mid,tr) > val)l = mid;
				else r = mid;
			}
			ans[l] = val++;
			s.erase(l);
			int p = *s.lower_bound(l);
			int v = myqry(l,tr);
			while(val < v){
//				cout << val << "x\n"; 
				v1[val] = l;
				v2[val] = tr;
				int t = *s.lower_bound(p);
				ans[t] = val++;
				s.erase(t);
				p = t + 1;
			}
			tl = l;
		}
		else{
			int l = tr,r = n - 1;
			while(r - l > 1){
				int mid = (l + r) >> 1;
				if(myqry(tl,mid) > val)r = mid;
				else l = mid;
			}
			ans[r] = val++;
			s.erase(r);
			int p = *prev(s.lower_bound(r));
			int v = myqry(tl,r);
			while(val < v){
//				cout << val << "y\n";
				v1[val] = tl;
				v2[val] = r;
				int t = *prev(s.upper_bound(p)); 
				ans[t] = val++;
				s.erase(t);
				p = t - 1;
			}
			tr = r;
		}
	}
	if(val == n - 1)
		for(int& i:ans)
			if(i == -1){
				i = n - 1;
				break;
			}
	return ans;
}
