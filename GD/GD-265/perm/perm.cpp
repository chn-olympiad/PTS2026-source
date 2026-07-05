#include "perm.h"
#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int maxn = 3e4 + 50, N = 105;

int C, T, v[maxn], a[maxn], ly[N][N], gt[maxn];

struct cstr{
	int l, r;
} y[maxn];

void Max(int &x, int y){ (x < y) && (x = y); }
void Min(int &x, int y){ (x > y) && (x = y); }

void init(int c, int t) {
	C = c, T = t; 
    return;
}

vector<int> perm(int n) {
	vector<int> ans;
	if(C <= 8){
		for(int i = 0; i < n; i++) y[i] = {-1, n}, v[i] = 0, a[i] = 0;
		for(int i = 0; i < n; i++) for(int j = 0; j < n; j++) ly[i][j] = 0;
		
		int l = 0, r = n - 2, p = -1;
		while(l <= r){
			int mid = (l + r) >> 1;
			if(query(0, mid) == 0) l = mid + 1, p = mid;
			else r = mid - 1;
		}
		p++;
		Max(y[0].l, p), Min(y[0].r, p);
		for(int i = 0; i < n; i++) if(i != p) ly[0][i] = 1;
		
		for(int i = 0; i <= p; i++){
			for(int j = p; j < n; j++){
				int p = query(i, j);
				if(p) Max(y[p - 1].l, i), Min(y[p - 1].r, j);
				for(int k = i; k <= j; k++) ly[p][k] = 1;
			}
		}
		
		for(int i = 0; i < n; i++) v[i] = a[i] = 0;
		int nl, nr;
		for(int i = 0, lst = -1; i < n; i++){
			int l = y[i].l, r = y[i].r;
			if(l < 0) continue;
			nl = l, nr = r;
			for(int k = l; k <= r; k++){
				if(!v[k] && !ly[lst + 1][k]){
					v[k] = 1, a[k] = lst + 1;
					break;
				}
			}
			for(int j = lst + 2, ps = nl; j <= i; j++){
				while(v[ps] && ps < nr) ps++;
				v[ps] = 1, a[ps] = j;
			}
			lst = i;
		}
	} else if(C <= 10){		
		for(int i = 0; i < n; i++) y[i] = {-1, n}, v[i] = gt[i] = a[i] = 0;
		
		for(int i = 0; i < 1; i++){
			for(int j = i; j < n; j++){
				int p = query(i, j);
				if(p) Max(y[p - 1].l, i), Min(y[p - 1].r, j);
				Max(gt[p], j + 1);
			}
		}
		
		for(int i = 0, lst = -1, ps = 0; i < n; i++){
			int l = y[i].l, r = y[i].r;
			if(l < 0) continue;
			v[gt[lst + 1]] = 1, a[gt[lst + 1]] = lst + 1;
			for(int j = lst + 2; j <= i; j++){
				while(v[ps] && ps < r) ps++;
				v[ps] = 1, a[ps] = j;
			}
			lst = i;
		}
	} else {
		for(int i = 0; i < n; i++) y[i] = {-1, n}, v[i] = gt[i] = a[i] = 0;
		
		int l = 0, r = n - 2, res = -1;
		while(l <= r){
			int mid = (l + r) >> 1;
			if(query(0, mid) == 0) l = mid + 1, res = mid;
			else r = mid - 1;
		}
		
		res++, a[res] = 0;
		l = res - 1, r = res + 1;
		int now = 1;
		while(0 <= l && r < n){
			int x = query(l, r - 1);
			if(x == now) a[r] = now, r++;
			else a[l] = now, l--;
			now++;
		}
		while(l >= 0) a[l--] = now++;
		while(r < n) a[r++] = now++;
	}
	
	
	for(int i = 0; i < n; i++) ans.push_back(a[i]);
	return ans;
}
