#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

const int N = 1e5 + 5;

map<pair<int, int>, int>vis;
int a[N], b[N], x, wyt[N];
set<int>s;

int Query(int l, int r){
	l--, r--;
 	if(vis.count({l, r}))return vis[{l, r}];
	return vis[{l, r}] = query(l, r);
}

vector<int> perm(int n){
	//cout << "???";
	vector<int>wyq;
	//return wyq;
	vis.clear();
	for(int i = 1; i <= n; ++i){
		s.insert(i);
		wyt[i] = 0;
	}
	x = 1;
	for(int i = n; i; i--){
		//cout << i << ' ' << i - 1 << '\n';
		if(!Query(1, i)){
			x = i + 1;
			break;
		}
		else{
			b[i] = Query(1, i);
		}
	}
	a[x] = 0;
	s.erase(x);
	wyt[0] = 1;
	for(int i = x + 1; i <= n; ++i){
		if(b[i] > b[i - 1]){
			a[i] = b[i - 1];
			wyt[b[i - 1]] = 1;
			s.erase(i);
		}
	}
	//cout << x << "\n";
	for(int i = 1; i <= x; ++i){
		b[i] = Query(i, n);
	}
	for(int j = 0; j < b[x]; j++){
		if(wyt[j])continue;
		auto it = s.lower_bound(x);
		a[*it] = j;
		//cout << *it << ' ' << "%%%" << '\n';
		s.erase(it);
	}
	//cout << "??";
	for(int i = x - 1; i; i--){
		if(b[i] > b[i + 1]){
			a[i] = b[i + 1];
			wyt[a[i]] = 1;
			//cout << "666\n";
			s.erase(i);
			//cout << i << ' ' << b[i + 1] << '\n';
			for(int j = b[i + 1] + 1; j < b[i]; j++){
				//cout << j << '\n';
				if(wyt[j])continue;
				auto it = s.lower_bound(i);
				a[*it] = j;
				//cout << *it << ' ' << "%%%" << '\n';
				s.erase(it);
			}
		}
	}
	//cout << "!!!\n";
	for(int j = b[1] + 1; j < n; ++j){
		if(wyt[j])continue;
		auto it = s.lower_bound(1);
		a[*it] = j;
		s.erase(it);
	}
	//return wyq;
	vector<int>e;
	for(int i = 1; i <= n; ++i)e.push_back(a[i]);
	//cout << '\n';
	return e;
}

void init(int c, int t){
}

