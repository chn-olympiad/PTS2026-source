#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;

const int N = 3e4 + 10;
int ID, t1, t2, st1[N], st2[N];

int get_0(int l, int r){
	if(l == r) return l;
	int mid = (l + r) >> 1;
	int x = query(l, mid), y = query(mid + 1, r);
	if(x == 0) return get_0(mid + 1, r);
	return get_0(l, mid);
}

std::vector<int> perm(int n){
	vector<int> ans;
	ans.resize(n), t1 = t2 = 0;
	int pos = get_0(0, n - 1);
	int nl = pos, nr = pos, lst = 1;
	ans[pos] = 0;
	if(ID == 11 || ID == 12){
		while(nl > 0 || nr < n - 1){
			if(nl == 0) ans[++nr] = lst;
			else if(nr == n - 1) ans[--nl] = lst;
			else{
				int x = query(nl, nr + 1);
				if(x != lst) ans[++nr] = lst;
				else ans[--nl] = lst;
			}
			++lst;
		}
	}else{
		while(nl > 0 || nr < n - 1){
			int x = query(nl, n - 1);
			if(x == lst){
				int y = query(0, nr);
				while(lst != y){
					int now = query(--nl, nr);
					st1[++t1] = nl;
					if(now != lst){
						for(int i = lst; i < now; ++i){
							if(t1) ans[st1[t1--]] = i;
							else ans[st2[t2--]] = i;
						}
						lst = now;
					}
				}
			}else{
				while(lst != x){
					int now = query(nl, ++nr);
					st2[++t2] = nr;
					if(now != lst){
						for(int i = lst; i < now; ++i){
							if(t2) ans[st2[t2--]] = i;
							else ans[st1[t1--]] = i;
						}
						lst = now;
					}
				}
			}
		}
	}
	return ans;
}

void init(int id, int T){
	ID = id;
	return;
}

/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/
