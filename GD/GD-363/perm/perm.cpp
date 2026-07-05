#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int mod = 1;

void init(int c, int t){
	if(c == 11 || c == 12) mod = 2;
	else mod = 1;
	return;
}

vector<int> perm(int n){
	if(mod == 1){
		int l = 0, r = n - 1, res = -1;
		while(l <= r){
			int mid = (l + r) / 2;
			int x = query(0, mid);
			if(x >= 1){
				res = mid, r = mid - 1;
			}else l = mid + 1;
		}
		int L = res, R = res;
		vector<int> v(n, -1);
		v[res] = 0;
		set<int> s; 
		for(int i = 1; i < n; i++){
			if(L > 0 && query(0, R) > i){
				int l = 0, r = L - 1, res = -1;
				while(l <= r){
					int mid = (l + r) / 2;
					int x = query(mid, R);
					if(x > i){
						res = mid, l = mid + 1;
					}else r = mid - 1;
				}
				for(int j = res + 1; j < L; j++){
					s.insert(j);
				}
				v[res] = i, L = res;
			}else{
				int l = R + 1, r = n - 1, res = -1;
				while(l <= r){
					int mid = (l + r) / 2;
					int x = query(L, mid);
					if(x > i){
						res = mid, r = mid - 1;
					}else l = mid + 1;
				}
				for(int j = R + 1; j < res; j++){
					s.insert(j);
				}
				v[res] = i, R = res;
			}
			int x = query(L, R);
			for(int j = i + 1; j < x; j++){
				v[*s.begin()] = j;
				s.erase(s.begin());
			}
			i = x - 1;
		}
		return v;
	}else{
		int l = 0, r = n - 1, res = -1;
		while(l <= r){
			int mid = (l + r) / 2;
			int x = query(0, mid);
			if(x > 0){
				res = mid, r = mid - 1;
			}else l = mid + 1;
		}
		vector<int> v(n);
		v[res] = 0;
		int L = res - 1, R = res + 1;
		int cnt = 0;
		while(L >= 0 || R < n){
			if(L < 0){
				v[R++] = ++cnt;
			}else if(R >= n){
				v[L--] = ++cnt;
			}else{
				int x = query(L, R - 1);
				if(x == cnt + 2){
					v[L--] = ++cnt;
				}else{
					v[R++] = ++cnt;
				}
			}
		}
		return v;
	}
}
