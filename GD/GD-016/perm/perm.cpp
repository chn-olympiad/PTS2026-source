#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 300005;
int n, fl[N], fr[N];
void init(int c, int t){ ;}
int qry(int l, int r){
	if(l == 0 && r == n - 1) return n;
	return query(l, r);
}
vector <int> perm(int _n){
	n = _n;
	vector <int> ans(n, -1), id(n, -1);
	int pos = 0;
	for(int i = n - 1; i >= 0; i--){
		int k = qry(0, i);
		if(k == 0){ pos = i + 1; break;}
		fl[i] = k;
	}
	for(int i = 0; i <= pos; i++) fr[i] = qry(i, n - 1);
	for(int i = pos - 1; i >= 0; i--)
		if(fr[i] != fr[i + 1]) ans[i] = fr[i + 1], id[fr[i + 1]] = i;
	for(int i = pos + 1; i < n; i++)
		if(fl[i] != fl[i - 1]) ans[i] = fl[i - 1], id[fl[i - 1]] = i;
	ans[pos] = 0, id[0] = pos;
	queue <int> q;
	for(int i = 0, l = pos, r = pos; i < n; i++)
		if(id[i] == -1){
			assert(!q.empty());
			ans[q.front()] = i, q.pop();
		} else{
			if(id[i] < l){
				for(int j = id[i] + 1; j < l; j++) q.push(j);
				l = id[i];
			} if(id[i] > r){
				for(int j = r + 1; j < id[i]; j++) q.push(j);
				r = id[i];
			}
		}
	return ans;
}
