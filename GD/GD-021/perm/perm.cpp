#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int maxn = 3e4 + 5;
int n, res[maxn];
void init(int c, int t) {
    return;
}
int pre[maxn], suf[maxn];
int premx[maxn], sufmx[maxn], use[maxn], lim[maxn];
struct node {
	int l, r, v; 
	friend bool operator<(node x, node y) {
		return (x.l < y.l);
	}
};
vector<node> id;
set<pair<int, int> > S;
vector<int> ans;
bool cmp(int x, int y) {
	return lim[x] > lim[y];
}
std::vector<int> perm(int N) {
	n = N;
	S.clear();
	for (int i = 0; i <= n; i++)
		pre[i] = suf[i] = 0, premx[i] = n - 1, sufmx[i] = 0, res[i] = -1, use[i] = 0;
	id.clear();
	int pos = 0, nw = 0;
	suf[0] = pre[n - 1] = n;
	for (int i = n - 1; i >= 0; i--) {
		if(!nw) {
			if(i == n - 1)
				pre[i] = n;
			else {
				pre[i] = query(0, i);
				if(pre[i] == 0) {
					pos = i + 1;
					suf[i + 1] = query(i + 1, n - 1);
					if(i != 0)
						suf[i] = query(i, n - 1);
					else
						suf[i] = n;
					nw = 1;
				}
			}
		}
		else {
			if(i != 0)
				suf[i] = query(i, n - 1);
			else
				suf[i] = n;
		}
	}
	res[pos] = 0;
	for (int i = 1; i < n; i++) {
		if(pre[i] != pre[i - 1]) {
			res[i] = pre[i - 1];
			use[res[i]] = 1;
		}
		premx[pre[i]] = min(premx[pre[i]], i);
//		cout << suf[i] << " ";
	}
//	cout << endl;
	for (int i = n - 2; i >= 0; i--) {
		if(suf[i] != suf[i + 1]) {
			res[i] = suf[i + 1];
			use[res[i]] = 1;
		}
		sufmx[suf[i]] = max(sufmx[suf[i]], i);
	}
	for (int i = n - 2; i >= 0; i--)
		premx[i] = min(premx[i], premx[i + 1]),
		sufmx[i] = max(sufmx[i], sufmx[i + 1]);
//	cout << premx[3] << " " << sufmx[3] << endl;
	for (int i = 0; i < n; i++)
		if(!use[i])
			id.push_back(node{sufmx[i], premx[i], i});
	sort(id.begin(), id.end());
	int p1 = 0;
	for (int i = 0; i < n; i++) {
		if(res[i] != -1)
			continue;
		while(p1 < id.size() && i >= id[p1].l)
			S.insert(make_pair(id[p1].r, id[p1].v)), p1++;
	//	cerr << i << " " << S.size() << " " << p1 << " " << id[p1].l << endl;
		set<pair<int, int> >::iterator it = S.begin(); 
		res[i] = (*it).second; S.erase(it);
	}
	ans.clear();
	for (int i = 0; i < n; i++)
		ans.push_back(res[i]);
	return ans;
}
