#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
typedef __int128 i128;
#define unmp unordered_map
#define vc vector
#define pb push_back
const int N = 3e4 + 5;
const int inf = 0x3f3f3f3f;
int C;
bool vis[N];
void init(int c, int t){
	C = c;
	return;
}
vc < int > perm(int n){
	memset(vis, 0, sizeof(vis));
	vc < int > ans;
	ans.resize(n);
	if (C == 9 || C == 10){
		ans[0] = 0;
		vis[0] = 1;
		int i = 1;
		int l = 1;
		int mx;
		while (l < n) {
			while (i < n && (mx = query(0, i)) <= l)
				i++;
			if (i >= n)
				break;
			ans[i] = l;
			vis[l] = 1;
			l = mx;
			i++;
		}
		int L = 0;
		for (int i = 1; i < n; i++) {
			if (ans[i] == 0) {
				while (L < n && vis[L] == 1)
					L++;
				if (L >= n)
					break;
				ans[i] = L;
				vis[L] = 1;
			}
		}
	}
	else if (C == 11 || C == 12) {
		int k;
		for (int i = 0; i < n; i++) {
			if (query(0, i) != 0) {
				vis[0] = 1;
				k = i;
				ans[k] = 0;
				break;
			}
		}
		for (int i = k + 1; i < n; i++) {
			ans[i] = query(0, i - 1);
			vis[ans[i]] = 1;
		}
		int R = n - 1;
		for (int i = 0; i < k; i++) {
			while (R >= 0 && vis[R] == 1)
				R--;
			ans[i] = R;
			vis[R] = 1;
		}
	}
	else{
		int L, R;
		int pos = inf;
		int l = 0, r = n - 1, mid;
		while (l <= r) {
			mid = (l + r) / 2;
			if (query(0, mid) > 0) {
				pos = min(pos, mid);
				r = mid - 1;
			}	
			else
				l = mid + 1;
		}
		int k = pos;
		ans[pos] = 0;
		vis[0] = 1;
		L = R = pos;
		int i = 1;
		int y = 1;
		while (i < n) {
			if (query(L, n - 1) > i) {
				pos = inf;
				l = R + 1, r = n - 1;
				while (l <= r) {
					mid = (l + r) / 2;
					if (query(L, mid) > i) {
						pos = min(pos, mid);
						r = mid - 1;
					}
					else
						l = mid + 1;
				}
				ans[pos] = i;
				vis[i] = 1;
				i = query(L, pos); 
				for (int j = R + 1; j < pos; j++) {
					while (y < i && vis[y] == 1)
						y++;
					if (y >= i)
						break;
					ans[j] = y;
					vis[y] = 1;
				} 
				R = max(R, pos);
			}
			else{
				pos = -1;
				l = 0, r = L - 1;
				while (l <= r) {
					mid = (l + r) / 2;
					if (query(mid, R) > i) {
						pos = max(pos, mid);
						l = mid + 1;
					}
					else
						r = mid - 1;
				}
				ans[pos] = i;
				vis[i] = 1;
				i = query(pos, R); 
				for (int j = pos + 1; j < L; j++) {
					while(y < i && vis[y] == 1)
						y++;
					if (y >= i)
						break;
					ans[j] = y;
					vis[y] = 1;
				}
				L = min(L, pos);
			}
		}
		int x = 0;
		for (int i = 0; i <= n - 1; i++) {
			if (ans[i] == 0 && i != k) {
				while (x < n && vis[x] == 1)
					x++;
				ans[i] = x;
				vis[x] = 1;
			}
		}
	}
	return ans;
}
