#include "perm.h"
using namespace std; 
void init(int c, int t){ //一个程序调用一次 
	return;
}
inline void tmpi(int &tmp, int &i, vector<int> &p, int &l, int &r, vector<bool> &vis){
	if(tmp <= i) return;
	for(int j = l + 1, k = i; j < r && k < tmp; ++j){
		while(k < tmp && vis[k]) ++k;
		if(k > tmp) break;
		if(p[j] == -1){
			p[j] = k;
			vis[k] = 1;
			++k;
		}
	}
	i = tmp;
	return;
}
vector<int> perm(int n){ //每组数据调用一次，返回答案 
	vector<int> p(n, -1);
	vector<bool> vis(n, 0);
	int l, r, tmp;
	for(int i = 0; i < n; ++i){
		if(query(i, i) > 0){
			p[i] = 0;
			l = r = i;
			vis[0] = 1;
			break;
		}
	}
	for(int i = 1; i < n; ){
		while(i < n && vis[i]) ++i;
		if(i >= n) return p;
		for(int j = l - 1; j >= 0; --j){
			tmp = query(j, r);
			if(tmp > i){
				p[j] = i; vis[i] = 1; ++i;
				while(i < n && vis[i]) ++i;
				if(i >= n) return p;
				l = j;
				tmpi(tmp, i, p, l, r, vis);
				while(i < n && vis[i]) ++i;
				if(i >= n) return p;
			}
		}
		for(int j = r + 1; j < n; ++j){
			tmp = query(l, j);
			if(tmp > i){
				p[j] = i; vis[i] = 1; ++i;
				while(i < n && vis[i]) ++i;
				if(i >= n) return p;
				r = j;
				tmpi(tmp, i, p, l, r, vis);
				while(i < n && vis[i]) ++i;
				if(i >= n) return p;
			}
		}
	}
	for(int j = 0, k = 0; j < n && k < n; ++j){
		if(p[j] != -1) continue;
		while(k < n && vis[k]) ++k;
		if(k >= n) break;
		p[j] = k;
		++k;
	}
	return p;
}