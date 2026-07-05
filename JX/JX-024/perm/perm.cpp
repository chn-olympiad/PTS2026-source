#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
// #define int long long
#define N 500231
const int INF = 2e9;
const int mod = 998244353;

int C = 0;

void init(int c, int t){
	freopen("perm.in", "r", stdin);
	freopen("perm.out", "w", stdout);
	C = c;
	return ;
}


vector <int> perm(int n){
	vector <int> p(n, -1);
	
	if((1 <= C && C <= 3) || n <= 10){
		vector <vector<int>> q(n, vector<int>(n));
		for(int i = 0; i < n; i++)
			for(int j = i; j < n; j++)
				q[i][j] = query(i, j);
		for(int i = 0; i < n; i++)
			p[i] = i;
		set <int> st;
		for(int i = 0; i <= n; i++)
			st.insert(i);
		do{
			bool flg = 1;
			for(int i = 0; i < n; i++){
				for(int j = i; j < n; j++)
					st.erase(p[j]);
				for(int j = n - 1; j >= i; j--)
					flg &= ((*st.begin()) == q[i][j]),
					st.insert(p[j]);
			}
			if(flg == 1)
				return p;
		}while(next_permutation(p.begin(), p.end()));
	}
	
	if(C == 9 || C == 10){
		set <int> st;
		vector <array<int, 2>> dot;
		for(int i = 0; i < n; i++) st.insert(i);
		int lst = 1;
		dot.push_back({0, 1});
		for(int i = 1; i < n; i++){
			int q = query(0, i);
			if(q > lst)
				dot.push_back({i, q}), lst = q;
		}
		p[0] = 0, st.erase(0);
		for(int i = 1; i < (int)dot.size(); i++){
			int id = dot[i][0], val = dot[i][1];
			int lval = dot[i - 1][1];
			while(lval < val)
				p[id] = lval, st.erase(id),
				id = *(--st.upper_bound(id)), lval++;
		}
		return p;
	}
	
	if(C == 11 || C == 12){
		int p0 = -1;
		int l = 0, r = n - 1;
		while(l < r){
			int mid = (l + r) >> 1;
			if(query(0, mid) > 0) r = mid;
			else l = mid + 1;
		}
		p0 = l;
		
		l = p0, r = p0;
		int now = 1;
		p[p0] = 0;
		while(l > 0 || r < n - 1){
			int q = query(l - 1, r);
			if(l != 0 && q > now)
				p[l - 1] = now, l--, now++;
			else if(r != n - 1)
				p[r + 1] = now, r++, now++;
			if(l == 0 && r == n - 1)
				break;
		}
		
		return p;
	}
	
	set <int> st;
	for(int i = 0; i < n; i++) st.insert(i);
	
	int p0 = -1;
	int l = 0, r = n - 1;
	while(l < r){
		int mid = (l + r) >> 1;
		if(query(0, mid) > 0) r = mid;
		else l = mid + 1;
	}
	p0 = l;
	st.erase(0);
	
	int L = p0, R = p0;
	int now = 1;
	while(L > 0 || R < n - 1){
		bool flg = 0;
		if(L != 0){
			l = 0, r = L - 1;
			while(l < r){
				int mid = (l + r) >> 1;
				if(query(mid, R) > now) l = mid + 1;
				else r = mid;
			}
			int q = query(l, R);
			if(q > now){
				while(now < q)
					p[l] = now, st.erase(l),
					l = *st.upper_bound(l), now++, flg = 1;
			}
		}
		if(flg == 0 && R != n - 1){
			l = R + 1, r = n - 1;
			while(l < r){
				int mid = (l + r) >> 1;
				if(query(L, mid) > now) r = mid;
				else l = mid + 1;
			}
			int q = query(L, r);
			if(q > now){
				while(now < q)
					p[r] = now, st.erase(r),
					r = *(--st.upper_bound(r)), now++;
			}
		}
		
		if(L == 0 && R == n - 1)
			break;
	}
	
	return p;
}





