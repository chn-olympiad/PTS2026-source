#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define rep(i, l, r) for(int i = l; i <= r; i++)
#define per(i, l, r) for(int i = l; i >= r; i--)
#define fpf(...) fprintf(stderr, __VA_ARGS__)

#include "perm.h"

int C, T;

void init(int c, int t){
	C = c, T = t;
}

map<tuple<int, int>, int> mp;
int get_query(int l, int r){
	if(mp.find({l, r}) == mp.end()){
		return mp[{l, r}] = query(l, r);
	}
	return mp[{l, r}];
}

namespace subtask_A{
	vector<int> perm_A(int n){
		set<int> pos;
		rep(i, 0, n - 1) pos.insert(i);
		vector<int> ans(n, -1);
		int num = 0;
		int L = 0, R = 0;
		
		{
			int res = 0;
			L = R = res;
			ans[res] = 0;
			pos.erase(pos.begin());
		}
		
		num = 1;
		
		while(num < n){ // finding num, satisfied num isn't in [L, R]
		
			bool flg = 0;
			if(L > 0){
				if(get_query(0, R) > num){
					flg = 0;
				}else{
					flg = 1;
				}
			}else if(R + 1 < n){
				flg = 1;
			}else{
				break;
			}
			if(flg == 0){ // num is in [0, L - 1]
				int l = 0, r = L - 1, res = 0;
				while(l <= r){
					int mid = (l + r) >> 1;
					if(get_query(mid, R) > num){ // num is in [mid, L - 1]
						res = mid;
						l = mid + 1;
					}else{
						r = mid - 1;
					}
				}
				L = res;
				
				ans[res] = num++;
				pos.erase(pos.find(res));
				
				int tmp = get_query(L, R);
				
				for(; num < tmp; num++){
					auto it = pos.lower_bound(L);
					if(it == pos.end()) break;
					int ps = *it;
					if(ps > R) break;
					ans[ps] = num;
					pos.erase(it);
				}
			}else{ // num is in [R + 1, n - 1]
				int l = R + 1, r = n - 1, res = 0;
				while(l <= r){
					int mid = (l + r) >> 1;
					if(get_query(L, mid) > num){ // num is in [R + 1, mid]
						res = mid;
						r = mid - 1;
					}else{
						l = mid + 1;
					}
				}
				R = res;
				
				ans[res] = num++;
				pos.erase(pos.find(res));
				
				int tmp = get_query(L, R);
				
				for(; num < tmp; num++){
					auto it = pos.lower_bound(L);
					if(it == pos.end()) break;
					int ps = *it;
					if(ps > R) break;
					ans[ps] = num;
					pos.erase(it);
				}
			}
		}
		return ans;
	}
}

namespace subtask_B{
	vector<int> perm_B(int n){
		set<int> pos;
		rep(i, 0, n - 1) pos.insert(i);
		vector<int> ans(n, -1);
		
		int L, R;
	
		{
			int l = 0, r = n - 1, res = 0;
			while(l <= r){
				int mid = (l + r) >> 1;
				if(get_query(l, mid) >= 1){
					res = mid;
					r = mid - 1;
				}else{
					l = mid + 1;
				}
			}
			L = R = res;
			ans[res] = 0;
			pos.erase(pos.find(res));
		}
		
		int cnt = 0;
		
		int num = 1;
		for(; num < n; num++){
			if(L == 0){
				for(R++; num < n; num++, R++){
					ans[R] = num;
				}
				break;
			}
			if(R == n - 1){
				for(L--; num < n; num++, L--){
					ans[L] = num;
				}
				break;
			}
			int res = get_query(L - 1, R);
			cnt++;
			if(res == num){
				ans[++R] = num;
			}else{
				ans[--L] = num;
			}
		}
		
		return ans;
	}
}

vector<int> perm(int n){
	mp.clear();
	
	if(C == 9 || C == 10){
		return subtask_A::perm_A(n);
	}
	if(C == 11 || C == 12){
		return subtask_B::perm_B(n);
	}
	
	set<int> pos;
	rep(i, 0, n - 1) pos.insert(i);
	vector<int> ans(n, -1);
	int num = 0;
	int L = 0, R = 0;
	
	{
		int l = 0, r = n - 1, res = 0;
		while(l <= r){
			int mid = (l + r) >> 1;
			if(get_query(l, mid) >= 1){
				res = mid;
				r = mid - 1;
			}else{
				l = mid + 1;
			}
		}
		L = R = res;
//		fpf("position of 0 is %d\n", res);
		ans[res] = 0;
		pos.erase(pos.find(res));
	}
	
	num = 1;
	
	while(num < n){ // finding num, satisfied num isn't in [L, R]
	
		bool flg = 0;
		if(L > 0){
			if(get_query(0, R) > num){
				flg = 0;
			}else{
				flg = 1;
			}
		}else if(R + 1 < n){
			flg = 1;
		}else{
			break;
		}
		
		if(flg == 0){ // num is in [0, L - 1]
			int l = 0, r = L - 1, res = 0;
			while(l <= r){
				int mid = (l + r) >> 1;
				if(get_query(mid, R) > num){ // num is in [mid, L - 1]
					res = mid;
					l = mid + 1;
				}else{
					r = mid - 1;
				}
			}
			L = res;
			
			ans[res] = num++;
			pos.erase(pos.find(res));
			
			int tmp = get_query(L, R);
			
			for(; num < tmp; num++){
				auto it = pos.lower_bound(L);
				if(it == pos.end()) break;
				int ps = *it;
				if(ps > R) break;
				ans[ps] = num;
				pos.erase(it);
			}
		}else{ // num is in [R + 1, n - 1]
			int l = R + 1, r = n - 1, res = 0;
			while(l <= r){
				int mid = (l + r) >> 1;
				if(get_query(L, mid) > num){ // num is in [R + 1, mid]
					res = mid;
					r = mid - 1;
				}else{
					l = mid + 1;
				}
			}
			R = res;
			
			ans[res] = num++;
			pos.erase(pos.find(res));
			
			int tmp = get_query(L, R);
			
			for(; num < tmp; num++){
				auto it = pos.lower_bound(L);
				if(it == pos.end()) break;
				int ps = *it;
				if(ps > R) break;
				ans[ps] = num;
				pos.erase(it);
			}
		}
	}
	return ans;
}
