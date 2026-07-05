#include <bits/stdc++.h>
#include "perm.h"

using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
#define fi first
#define se second
#define pb push_back
#define mkp make_pair

int query(int l, int r);

int subid, T;
void init(int c, int t) {
	subid = c, T = t;
}
const int N = 3e4 + 5;

struct Node { //一个极小mex区间 
	int l, r, v;
};
bool cmp(Node x, Node y) {
	return x.v < y.v;
}
vector<Node> v;

int n;
vector<int> q;
bool vis[N];

mt19937 rnd(time(0));

namespace Baoli { //n次求极小mex区间，预计100pts 
	const int N = 30005;
	int pfx[N], suf[N];
	int cc = 0;
	int val(int i, int j) {
		if (i > j)
			return 0;
		if (pfx[j] == -1)
			pfx[j] = query(0, j), cc++;
		if (suf[i] == -1)
			suf[i] = query(i, n - 1);
		return min(pfx[j], suf[i]);
	}
	void slv() {
		cc = 0;
		for (int i = 0; i < n; i++)
			pfx[i] = suf[i] = -1;
		pfx[n - 1] = suf[0] = n;
		v.clear();
		
		int nowl = 0, nowr = n - 1;
		v.pb(Node{nowl, nowr, n});
		
		while (true) {
			//l,r哪边大缩哪边
			bool isleft = val(nowl, nowr - 1) < val(nowl + 1, nowr); 
//			cout << nowl << "," << nowr << ":" << isleft << endl;
			if (isleft) { //缩左边 
				do {
					nowl++;
				} while (val(nowl, nowr) == val(nowl + 1, nowr));
			}
			else {
				do {
					nowr--;
				} while (val(nowl, nowr) == val(nowl, nowr - 1));
			}
			v.pb(Node{nowl, nowr, val(nowl, nowr)});
			if (nowl == nowr)
				break;
		}
	}
}

void calcv() {
	Baoli::slv();
}

vector<int> tmp[N]; //记录每个区间要放什么 
vector<int> getans() {
	q.clear();
	q.resize(n);
	for (int i = 0; i < n; i++)
		q[i] = -1, vis[i] = 0;
	sort(v.begin(), v.end(), cmp);
	
//	for (auto u: v)
//		cout << u.l << ' ' << u.r << '\n';
	
	for (int i = 0; i < v.size() - 1; i++) {	
		//先让上一层放好我的mex
		if (v[i + 1].l != v[i].l)
			q[v[i + 1].l] = v[i].v;
		else
			q[v[i + 1].r] = v[i].v;
		vis[v[i].v] = true;
	}
	for (int i = 0, now = 0; i < v.size(); i++) {
		while (now < v[i].v) {
			if (!vis[now])
				tmp[i].pb(now);
			now++;
		}
	}
	
	for (int i = 0; i < v.size(); i++) {
		if (tmp[i].empty())
			continue;
		reverse(tmp[i].begin(), tmp[i].end());
		if (q[v[i].l] == -1) {
			q[v[i].l] = tmp[i].back();
			tmp[i].pop_back();
		}
		else if (q[v[i].r] == -1) {
			q[v[i].r] = tmp[i].back();
			tmp[i].pop_back();
		}
		
		for (int j = v[i].l; !tmp[i].empty() && j <= v[i].r; j++)
			if (q[j] == -1) {
				q[j] = tmp[i].back();
				tmp[i].pop_back();
			}
	}
	
	return q;
}

vector<int> perm(int _n) { 
	n = _n;
	calcv();
	getans();
	return q;
}
