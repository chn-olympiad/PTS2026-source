#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int a[500006],testid,Last,N;
bool vis[500006];
multiset<int> s;
vector<int> W;
void init(int c, int t) {
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	testid = c;
    return;
}
int Query(int l,int r){
	if(l > r||l < 1||r > N) return 0;
	Last = query(l-1,r-1);
	return Last;
}
void add(int l,int val){
	a[l] = val;
	vis[val] = 1;
	s.erase(l);
}
int doit(int l,int r,int L,int R){
	if(l > r) return L;
	while(1){
		auto p = s.lower_bound(l);
		if(p == s.end()) break;
		int G = *p;
		if(G > r){
			break;
		}
		if(L > R) break;
		a[G] = L;
		vis[L] = 1;
		L++; 
		s.erase(G);
	}
	return L;
}
vector<int> perm(int n) {
	N = n;
	s.clear();
	W.clear();
	for(int i = 1;i <= n; i++)
		s.insert(i),vis[i-1] = 0;
	int pos = 0;
	if(9 <= testid&&testid <= 10)
		pos = 1;
	else{
		int l = 1,r = n;
		while(l <= r){
			int mid = (l+r)>>1;
			if(Query(l,mid-1))
				r = mid-1;
			else if(Query(mid,mid) == 1){
				pos = mid;
				break;
			}else l = mid+1;
		}
	}
	add(pos,0);
	int L = pos,R = pos;
	if(4 <= testid&&testid <= 8){
		for(int i = 1;i < n; i++){
			if(L == 1||Query(L,R+1) > i)
				a[++R] = i;
			else
				a[--L] = i;
		}
	}else{
		for(int i = 1;i < n; i++){
			if(L == 1||Query(L,n) > i){
				for(int j = R+1;j <= n; j++)
					if(Query(L,j) > i){
						int lasti = i;
						i = doit(L,j-1,i+1,Last-1)-1;
						R = j;
						add(R,lasti);
						break;
					}
			}else{
				for(int j = L-1;j >= 1; j--)
					if(Query(j,R) > i){
						int lasti = i;
						i = doit(j+1,R,i+1,Last-1)-1;
						L = j;
						add(L,lasti);
						break;
					}
			}
			if(R-L+1 == Last){
				int lastp = 0;
				while(vis[lastp]) lastp++;
				while(1){
					auto p = s.lower_bound(L);
					if(p == s.end()) break;
					int G = *p;
					if(G > R) break;
					a[G] = lastp;
					vis[lastp] = 1;
					while(vis[lastp]) lastp++;
					s.erase(G);
				}
				i = lastp-1;
			}
		}
	}
	for(int i = 1;i <= n; i++)
		W.push_back(a[i]);
	return W;
}
