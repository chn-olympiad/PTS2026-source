#include "perm.h"
#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
#include<vector>
#include<queue>
using namespace std;
#define fi first
#define se second
//#define int long long
//inline int read() {
//	int a = 0, b = 1; char c = getchar();
//	while(c < '0' || c > '9') b = ((c == '-') ? -b : b), c = getchar();
//	while(c >= '0' && c <= '9') a = (a << 3) + (a << 1) + (c - '0'), c = getchar();
//	return a * b;
//}
int C, T;
void init(int c, int t) {
	C = c, T = t;
}
pair<int, int> pos[100010];
int vis[100010];
int pcnt;
std::vector<int> perm(int n) {
	vector<int> ans(n);
	for(int i = 0; i < n; i++) ans[i] = -1;
	for(int i = n - 2, lst = n; i >= 0; i--) {
		if(lst == 0) break;
		int qry = query(0, i);
		if(qry != lst) ans[i + 1] = qry;
		lst = qry;
	}
	for(int i = 1, lst = n; i <= n - 1; i++) {
		if(lst == 0) break;
		if(ans[i - 1] == 0) break;
		int qry = query(i, n - 1);
		if(qry != lst) ans[i - 1] = qry;
		lst = qry;
	}
	pcnt = 0;
	for(int i = 0; i < n; i++) {
		if(ans[i] != -1) ++pcnt, pos[pcnt].fi = ans[i], pos[pcnt].se = i, vis[ans[i]] = 1;
	}
	sort(pos + 1, pos + pcnt + 1);
	int npos = 0;
	for(int i = 2, l = pos[1].se, r = pos[1].se; i <= pcnt; i++) {
		if(pos[i].se < l) {
			for(int j = pos[i].se + 1; j <= l - 1; j++) {
				npos++;
				while(vis[npos]) npos++;
				ans[j] = npos;
			}
			l = pos[i].se;
		}
		else {
			for(int j = r + 1; j <= pos[i].se - 1; j++) {
				npos++;
				while(vis[npos]) npos++;
				ans[j] = npos;
			}
			r = pos[i].se;
		}
	}
	for(int i = 0; i < n; i++) vis[i] = 0;
	return ans;
}
