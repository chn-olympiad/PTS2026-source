#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4+9;
int C, T;
bool cmp(int x, int y){
	return x > y;
}
void init(int c, int t){
	C = c, T = t;
	return;
}
int l[N], r[N];
bool f[N];
vector<int> perm(int n){
	memset(f, false, sizeof(f));
	vector<int> res = vector<int>(n, -1);
	int lst = n, flz;
	vector<int> v;
	for(int i = 1; i < n; i++){
		int nw = query(i, n-1);
		if(lst != nw){
			v.push_back(nw);
			f[nw] = true;
			res[i-1] = nw;
			lst = nw;
		}
		if(nw == 0){
			flz = i-1;
			break;
		}
	}
	lst = n;
	for(int i = n-2; i >= flz; i--){
		int nw = query(0, i);
		if(lst != nw){
			v.push_back(nw);
			f[nw] = true;
			res[i+1] = nw;
			lst = nw;
		}
	}
	sort(v.begin(), v.end(), cmp);
	lst = 0;
	for(int i = 1; i < n; i++){
		if(res[i] != -1 && res[i] != res[lst]){
			l[max(res[lst], res[i])] = lst+1;
			r[max(res[lst], res[i])] = i-1;
			lst = i;
		}
	}
	vector<int> add;
	for(int i = n-1; i >= 0; i--){
		if(!f[i]) add.push_back(i);
	}
	int cur = 0;
	for(int i = 0; i < v.size()-1; i++){
		for(int j = l[v[i]]; j <= r[v[i]]; j++){
			if(cur == add.size()) return res;
			res[j] = add[cur];
			cur++;
		}
	}
	return res;
}
