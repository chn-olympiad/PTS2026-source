#include <bits/stdc++.h>
#include "perm.h"
#define place(p, x) Perm[p] = (x), merge((p), (p) + 1)
using namespace std;
const int N = 3e4 + 5;
int id;

void init(int c, int t){
	id = c; return void("rp++");
}

map<pair<int, int>, int> Q;
int qry(int l, int r){
//	cerr << "qry: " << l << ' ' << r << endl;
	if(Q.count({l, r})) return Q[{l, r}];
	return Q[{l, r}] = query(l, r);
}

int fa[N];
int find(int x){return fa[x] == x ? x : fa[x] = find(fa[x]);}
void merge(int x, int y){x = find(x), y = find(y), fa[x] = y;}

std::vector<int> perm(int n){	
	Q.clear(); iota(fa, fa + n + 1, 0);
	vector<int> Perm(n, -1);
	int l = 0, r = n - 1, p = 0;
	while(l <= r){
		int mid = (l + r) >> 1;
		if(qry(l, mid)) p = mid, r = mid - 1;
		else l = mid + 1;
	}
	place(p, 0);
	if(p != 0) place(0, qry(1, n - 1));
	if(p != n - 1) place(n - 1, qry(0, n - 2));
	int L = p, R = p;
	for(int i=1; i<n; i++){
		if(i == Perm[0]){L = 0; continue;}
		if(i == Perm[n-1]){R = n - 1; continue;}
		if(id == 11 || id == 12){
			if(L > 0 && qry(L - 1, R) > i) L--, place(L, i);
			else R++, place(R, i);
			continue;
		}
		if(qry(L, R) > i){int p = find(L); place(p, i);}
		else if(L > 0 && qry(L - 1, R) > i) L--, place(L, i);
		else if(R < n - 1 && qry(L, R + 1) > i) R++, place(R, i);
		else if(qry(0, R) > i){
			int l = 0, r = L - 1, p = 0;
			while(l <= r){
				int mid = (l + r) >> 1;
				if(qry(mid, R) > i) p = mid, l = mid + 1;
				else r = mid - 1;
			}
			place(p, i), L = p;
		} else {
			int l = R + 1, r = n - 1, p = n - 1;
			while(l <= r){
				int mid = (l + r) >> 1;
				if(qry(L, mid) > i) p = mid, r = mid - 1;
				else l = mid + 1;
			}
			place(p, i), R = p;
		}
	}
	return Perm;
}
