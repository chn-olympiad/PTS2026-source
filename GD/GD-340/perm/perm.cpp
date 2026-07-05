#include "perm.h"
#include <bits/stdc++.h>

const int N = 3e4 + 7;

void init(int c, int t) {
}

int z;
using P = std::pair<int, int>;
std::vector<int> mxi[N], mxe[N], mni[N], mne[N];
std::vector<P> p[N];

std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

struct PQ {
	std::priority_queue<int> pq, rm;
	void _do() {
		while (!rm.empty() && pq.top() == rm.top())
			pq.pop(), rm.pop();
	}
	void insert(int a) {
		pq.push(a);
	}
	void remove(int a) {
		rm.push(a);
	}
	int top() {
		return _do(), pq.top();
	}
	void clear() {
		while (!pq.empty())
			pq.pop();
		while (!rm.empty())
			rm.pop();
	}
} mx, mn;

std::vector<int> perm(int n) {
	z = 0;
	
	for (int i = 0; i < n; ++i)
		mxi[i].clear(), mxe[i].clear(), mni[i].clear(), mne[i].clear(), p[i].clear();
	for (int i = n - 2; i >= 0; --i) {
		int a = query(0, i);
		mxi[0].push_back(i);
		mxe[a].push_back(i);
		mni[a].push_back(i + 1);
		mne[a + 1].push_back(i + 1);
		if (a == 0) {
			z = i + 1;
			break;
		}
	}
	for (int i = 1; i <= z; ++i) {
		int a = query(i, n - 1);
		mni[0].push_back(i);
		mne[a].push_back(i);
		mxi[a].push_back(i - 1);
		mxe[a + 1].push_back(i - 1);
	}
	mx.clear(), mn.clear(), mx.insert(-(n - 1)), mn.insert(0);
	for (int i = 0; i < n; ++i) {
		for (int a : mxi[i])
			mx.insert(-a);
		for (int a : mxe[i])
			mx.remove(-a);
		for (int a : mni[i])
			mn.insert(a);
		for (int a : mne[i])
			mn.remove(a);
		p[mn.top()].emplace_back(-mx.top(), i);
	}
	std::vector<int> res(n, 0);
	for (int i = 0; i < n; ++i) {
		for (P a : p[i])
			pq.push(a);
		res[i] = pq.top().second;
		pq.pop();
	}
	return res;
}
