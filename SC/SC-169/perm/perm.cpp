#include<bits/stdc++.h>
#include"perm.h"
#define itn int
#define pii pair<int,int>
#define fi first
#define se second
#define el cout<<"\n";
#define double long double
//#define int long long
using namespace std;
int tc, que[110][110], ap[30010], cnt, Isinefunc;
void init(int c, int t) {
	tc = c;
}
itn get_mex(int l, itn r) {
	if (r < l)return 0;
	for (int i = 0; i < 30010; i++)
		if (ap[i] != -1) {
			if ((l > ap[i] || r < ap[i]))
				return i;
		} else break;
	if (que[l][r] != -1)return que[l][r];
	return que[l][r] = query(l, r);
}
std::vector<int> perm(int n) {
	memset(que, -1, sizeof(que));
	cnt = 0;
	vector<int>a(n);
	memset(ap, -1, sizeof(ap));
	for (int i = 0; i < n; i++)a[i] = -1;
	if (tc == 11 || tc == 12) {
		int l = 0, r = n - 1;
		while (l < r) {
			int mid = (l + r) >> 1;
			if (get_mex(l, mid))r = mid;
			else l = mid + 1;
		}
		a[l] = 0;
		int now = 0;
		for (int i = 1; i = n; i++) {
			if (query(l, n - 1) == now + 1) {
				l--;
				a[l] = ++now;
			} else {
				r++;
				for (int j = r; j < n; j++) {
					a[j] = ++now;
					if (now == query(l, n - 1) -1)break;
				}
			}
			if (now == n - 1)break;
		}
		return a;
	}
	if (tc == 9 || tc == 10) {
		a[0] = 0;
		ap[0] = 0;
	}
	for (int i = 0; i < n; i++)
		for (int j = i; j < n; j++) {
			if ((!i) && (!j))continue;
			if (get_mex(i, j) != get_mex(i, j - 1))
				if (ap[get_mex(i, j - 1)] == -1) {
					a[j] = get_mex(i, j - 1);
					cnt++;
					ap[get_mex(i, j - 1)] = j;
				}
		}
	for (int j = n - 1; ~j; j--)
		for (int i = j; ~i; i--)
			if (get_mex(i, j) != get_mex(i + 1, j))
				if (ap[get_mex(i + 1, j)] == -1) {
					a[i] = get_mex(i + 1, j);
					cnt++;
					if (cnt >= n)return a;
					ap[get_mex(i + 1, j)] = i;
				}
	for (int j = n - 1; ~j; j--)
		for (int i = j; ~i; i--)
			if (get_mex(i, j) != get_mex(i + 1, j)) {
				int now = get_mex(i + 1, j);
				for (int k = i; k <= j; k++) {
					while (ap[now] != -1)now++;
					if (now >= get_mex(i, j))break;
					if (a[k] < 0) {
						a[k] = now;
						cnt++;
						if (cnt >= n)return a;
						ap[now] = k;
					}
				}
			}
	for (int i = 0; i < n; i++)
		for (int j = i; j < n; j++) {
			if ((!i) && (!j))continue;
			if (get_mex(i, j) != get_mex(i, j - 1)) {
				int now = get_mex(i, j - 1);
				for (int k = j; k >= i; k--) {
					while (ap[now] != -1)now++;
					if (now >= get_mex(i, j))break;
					if (a[k] < 0) {
						a[k] = now;
						cnt++;
						if (cnt >= n)return a;
						ap[now] = k;
					}
				}
			}
		}
	return a;
}