#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
typedef pair < int, int > pii;

void init(int c, int t) {
	return ;
}

bool cmp(pii x, pii y) {
	return x.first > y.first;
}

std::vector<int> perm(int n) {
	vector < int > ans(n, 0);
	vector < int > qans(n, 0); vector < int > s(n, 0); vector < pii > wnt; vector < int > nouse;
	int pos = 0;
	for (int i = n - 1; i > 0; i --) {
		int w = query(0, i - 1);
		if (w == 0) {
			pos = i;
			break ;
		}
		qans[i] = w;
		if (i == n - 1) {
			ans[i] = w;
			s[w] = 1;
		} else {
			if (qans[i] < qans[i + 1]) {
				ans[i] = w;
				s[w] = 1;
			} else {
				ans[i] = qans[i + 1] + 1;
				wnt.push_back(make_pair(ans[i], i));
			}
		}
	}
	for (int i = 0; i < pos; i ++) {
		int w = query(i + 1, n - 1); qans[i] = w;
		if (i == 0) {
			ans[i] = w;
			s[w] = 1;
		} else {
			if (qans[i] < qans[i - 1]) {
				ans[i] = w;
				s[w] = 1;
			} else {
				ans[i] = qans[i - 1] + 1;
				wnt.push_back(make_pair(ans[i], i));
			}
		}
	}
	for (int i = n - 1; i > 0; i --) 
		if (!s[i]) 
			nouse.push_back(i);
	sort(wnt.begin(), wnt.end(), cmp);
	for (int i = 0; i < (int)wnt.size(); i ++) {
		pii tmp = wnt[i];
		ans[tmp.second] = nouse[i];
	}
	return ans;
}
