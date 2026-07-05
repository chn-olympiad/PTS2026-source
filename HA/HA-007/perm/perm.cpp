#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define ll long long
#define ull unsigned ll
#define db double
#define pir pair<int, int>
#define fs first
#define sc second
#define Ciallo true
#define MAXN 30010

ll read(){
	ll f = 1, s = 0;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		s = s * 10 + c - '0';
		c = getchar();
	}
	return s * f;
}

namespace dsu{
	int fa[MAXN],siz[MAXN];
	void init(int n){
		for(int i = 0;i <= n; ++i){
			fa[i] = i, siz[i] = 1;
		}
	}
	
	int get(int x){
		if(fa[x] == x)return x;
		else return fa[x] = get(fa[x]);
	}
	
	void merge(int x, int y){
		x = get(x), y = get(y);
		if(x == y)return;
		fa[x] = y;
		siz[y] += siz[x];
	}
}

void init(int c, int t){
	return;
}

//int query(int l, int r);

//int t[MAXN],t2[MAXN];
//vector <int> a(MAXN);
//int cnt = 0;
//int query(int l, int r){
//	++ cnt;
//	for(int i = l;i <= r; ++i){
//		t[a[i]] ++;
//	}
//	int ret = 0;
//	for(int i = 0;i < 1000000; ++i){
//		if(!t[i]){
//			ret = i;
//			break;
//		}
//	}
//	
//	for(int i = l;i <= r; ++i){
//		t[a[i]] --;
//	}
//	return ret;
//}
//
//bool chk(int l, int r, vector <int> ans){
//	for(int i = l;i <= r; ++i){
//		t[a[i]] ++;
//	}
//	for(int i = l;i <= r; ++i){
//		t2[ans[i]] ++;
//	}
//	
//	int ret1 = 0, ret2 = 0;
//	for(int i = 0;i < 1000000; ++i){
//		if(!t[i]){
//			ret1 = i;
//			break;
//		}
//	}
//	for(int i = 0;i < 1000000; ++i){
//		if(!t2[i]){
//			ret2 = i;
//			break;
//		}
//	}
//	
//	for(int i = l;i <= r; ++i){
//		t[a[i]] --;
//	}
//	for(int i = l;i <= r; ++i){
//		t2[ans[i]] --;
//	}
//	if(ret1 != ret2){
//		cerr << "Wrong " << l << " " << r << " " << ret1 << " " << ret2 << endl;
//	}
//	return ret1 == ret2;
//}

std::vector <int> perm(int n){
	vector <int> ans(n);
	dsu::init(n);
	
	// find 0
	int pos0 = 0;
	{
		int l = 0, r = n - 1;
		while(r > l){
			int mid = (l + r) >> 1;
			int ret = query(0, mid);
			if(ret > 0)r = mid;
			else l = mid + 1;
		}
		pos0 = l;
	}
	
	// find 1
	int pos1 = 0;
	{
		bool isright = false;
		if(pos0 < n - 1){
			int ret = query(pos0, n - 1);
			if(ret > 1)isright = Ciallo;
		}
		
		if(isright){
			int l = pos0 + 1, r = n - 1;
			while(r > l){
				int mid = (l + r) >> 1;
				int ret = query(pos0, mid);
				if(ret > 1)r = mid;
				else l = mid + 1;
			}
			pos1 = l;
		}else{
			int l = 0, r = pos0 - 1;
			while(r > l){
				int mid = (l + r + 1) >> 1;
				int ret = query(mid, pos0);
				if(ret > 1)l = mid;
				else r = mid - 1;
			}
			pos1 = l;
		}
	}
	
	int L = min(pos0, pos1), R = max(pos0, pos1);
	dsu::merge(pos0, pos0 + 1);
	dsu::merge(pos1, pos1 + 1);
	ans[pos0] = 0, ans[pos1] = 1;
	
	for(int i = 2;i < n; ++i){
		// i is in [L, R]
		if(R - L + 1 >= i){
			int ret = query(L, R);
			if(ret > i){
				int pos = dsu::get(L);
				ans[pos] = i;
				dsu::merge(pos, pos + 1);
				continue;
			}
		}
		
		bool isright = false;
		if(R < n - 1){
			int ret = query(L, n - 1);
			if(ret > i)isright = Ciallo;
		}
		
		if(isright){
			int l = R + 1, r = n - 1;
			while(r > l){
				int mid = (l + r) >> 1;
				int ret = query(L, mid);
				if(ret > i)r = mid;
				else l = mid + 1;
			}
			ans[l] = i;
			dsu::merge(l, l + 1);
			R = l;
		}else{
			int l = 0, r = L - 1;
			while(r > l){
				int mid = (l + r + 1) >> 1;
				int ret = query(mid, R);
				if(ret > i)l = mid;
				else r = mid - 1;
			}
			ans[l] = i;
			dsu::merge(l, l + 1);
			L = l;
		}
	}
	
	return ans;
}

//int main(){
//	freopen("prem.in", "r", stdin);
//	int c = read(),t = read();
//	init(c, t);
//	while(t --){
//		int n = read();
//		for(int i = 0;i < n; ++i)a[i] = read();
//		cnt = 0;
//		vector <int> ret = perm(n);
////		for(auto y : ret)cerr << y << " ";
////		cerr << endl;
//		
//		bool flag = Ciallo;
//		for(int l = 0;l < n; ++l){
//			for(int r = l; r < n; ++r){
//				if(!chk(l, r, ret)){
//					flag = false;
// 					break;	
//				}
//			}
//			if(!flag)break;
//		}
//		
//		if(flag)cout << "Correct. \n" << cnt << endl;
//		else cout << "Wrong Answer\n";
//	}
//}

