#include "perm.h"
#include <unordered_map>
#include <algorithm>

int cc;

void init(int c , int t){
	cc = c;
}

std::unordered_map <int , int> qqq;

int orz_chm;
int numl[30005] , numr[30005];

inline int chm_query(int l , int r){
	if(qqq[l * 100000 + r]) return qqq[l * 100000 + r];
	int t = query(l , r); qqq[l * 100000 + r] = t;
	for(int i = orz_chm;i < t;i++) numl[i] = std::max(numl[i] , l) , numr[i] = std::min(numr[i] , r);
	return t;
}

std::vector <int> baoli(int n){
	std::vector <int> ret;
	std::vector <bool> vis;
	qqq.clear();
	for(int i = 0;i < n;i++) ret.push_back(0) , vis.push_back(0);
	int p0 = 0;
	
	int ll = 0 , rr = n - 1;
	while(ll < rr){
		int mid = (ll + rr) >> 1;
		if(chm_query(ll , mid) == 0) ll = mid + 1;
		else rr = mid; 
	}
	p0 = ll; vis[p0] = 1;

	int l0 = p0 , r0 = p0;
	for(int i = 1;i < n;i++){
		int l = l0 - 1 , t; bool found = 0;
		while(l >= 0) if((t = chm_query(l , r0)) > i){
			for(int j = i , nw = l;j < t;j++){
				while(vis[nw]) nw++;
				vis[nw] = 1; ret[nw] = j;
			}
			l0 = l; i = t - 1;
			found = 1; break;
		} else l--;
		if(found) continue;
		int r = r0 + 1;
		while(r < n) if((t = chm_query(l0 , r)) > i){
			for(int j = i , nw = r;j < t;j++){
				while(vis[nw]) nw--;
				vis[nw] = 1; ret[nw] = j;
			}
			r0 = r; i = t - 1;
			found = 1; break;
		} else r++;
		if(found) continue;
		for(int j = i , nw = 0;j < n;j++){
			while(vis[nw]) nw++;
			vis[nw] = 1; ret[nw] = j;
		}
		break;
	}
	return ret;
}


bool vis[30005];
std::vector <int> bound(int n){
	std::vector <int> ret;
	qqq.clear();
	for(int i = 0;i < n;i++) ret.push_back(0);
	for(int i = 0;i < n;i++) vis[i] = 0;
	for(int i = 0;i < n;i++) numl[i] = 0 , numr[i] = n - 1;
	int p0 = 0;
	
	orz_chm = 1;
	int ll = 0 , rr = n - 1;
	while(ll < rr){
		int mid = (ll + rr) >> 1;
		if(chm_query(ll , mid) == 0) ll = mid + 1;
		else rr = mid; 
	}
	p0 = ll; vis[p0] = 1;

	int l0 = p0 , r0 = p0;
	for(int i = 1;i < n;i++){
		orz_chm = i + 1;
		int l = -1 , r = -1;
		ll = numl[i]; rr = std::min(l0 - 1 , numr[i]);
		while(ll <= rr){
			int mid = (ll + rr) >> 1;
			if(chm_query(mid , r0) > i){ l = mid; ll = mid + 1; }
			else rr = mid - 1;
		}
		if(l != -1){
			int t = chm_query(l , r0);
			for(int j = i , nw = l;j < t;j++){
				while(vis[nw]){ nw++; if(nw > n){ ret[0] = -114514; return ret; } }
				vis[nw] = 1; ret[nw] = j;
			}
			l0 = l; i = t - 1;
			continue;
		}

		ll = std::max(r0 + 1 , numl[i]); rr = numr[i];
		while(ll <= rr){
			int mid = (ll + rr) >> 1;
			if(chm_query(l0 , mid) > i){ r = mid; rr = mid - 1; }
			else ll = mid + 1;
		}
		if(r != -1){
			int t = chm_query(l0 , r);
			for(int j = i , nw = r;j < t;j++){
				while(vis[nw]){ nw--; if(nw < 0){ ret[0] = 114514; return ret; }}
				vis[nw] = 1; ret[nw] = j;
			}
			r0 = r; i = t - 1;
			continue;
		}

		for(int j = i , nw = 0;j < n;j++){
			while(vis[nw]) nw++;
			vis[nw] = 1; ret[nw] = j;
		}
		break;
	}
	return ret;
}


std::vector <int> perm(int n){
	if(1 <= cc && cc <= 3)
		return baoli(n);
	return bound(n);
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static