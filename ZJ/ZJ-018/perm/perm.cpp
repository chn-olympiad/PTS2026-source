// #ifdef cjr
// #include <bits/stdc++.h>
// #include "perm.h"
// namespace grader {
// 	int n, m;
// 	std::vector<int> p;
// 	int ask(std::vector<int> w) {
// 		std::vector<int> s(n);
// 		for (int x: w) s[x] = 1;
// 		for (int i = 0; i < n; i++)
// 			if (!s[i])
// 				return i;
// 		return n;
// 	}
// 	int query(int l, int r) {
// 		if (l < 0 or r > n - 1 or l > r) {
// 			std::cout << "Invalid operation." << std::endl;
// 			exit(0);
// 		}
// 		m++;
// 		return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
// 	}
// }
// int query (int l, int r) {
// 	return grader::query(l, r);
// }
// void init(int c,int t);
// std::vector<int> perm(int n);
// // int all;
// signed main() {
// 	double ttt=0;
// 	int c, t, m = 0;
// 	std::cin >> c >> t;
// 	init(c, t);
// 	for (int i = 1; i <= t; i++) {
// 		int n;
// 		std::cin >> n;
// 		std::vector<int> p(n);
// 		for (int j = 0; j < n; j++) std::cin >> p[j];
// 		grader::n = n;
// 		grader::m = 0;
// 		grader::p = p;
// 		double ts=clock();
// 		auto q = perm(n);
// 		double tt=clock();
// 		ttt+=(tt-ts)/CLOCKS_PER_SEC;
// 		if (static_cast<int>(q.size()) != n) {
// 			std::cout << "Invalid operation." << std::endl;
// 			return 0;
// 		}
// 		std::vector<int> f(n);
// 		for (int j = 0; j < n; j++) {
// 			if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
// 				std::cout << "Wrong answer." << std::endl;
// 				return 0;
// 			}
// 			f[q[j]] = 1;
// 		}
// 		for (int l = 0; l < n; l++)
// 			for (int r = l + 1; r < n; r++) {
// 				int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
// 				int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
// 				if (resp != resq) {
// 					std::cout << "Wrong answer." << std::endl;
// 					return 0;
// 				}
// 			}
// 		m = std::max(m, grader::m);
// 	}
// 	std::cout << "Correct.\n" << m << std::endl;
// 	std::cout << ttt << std::endl;
// 	return 0;
// }
// #endif
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define For(i,l,r) for(int i=(l);i<=(r);++i)
#define Rof(i,l,r) for(int i=(l);i>=(r);--i)
template<int mod,int N> struct HMAP{
	int lnk[mod],cnt;
	struct node{
		int c,nxt;
		long long v;
	}a[N];
	void clear(){
		For(i,0,mod-1) lnk[i]=0;
		cnt=0;
	}
	int&operator[](long long x){
		// int h=((x<<2)^(x>>2))%mod;
		int h=x%mod;
		for(int i=lnk[h];i;i=a[i].nxt) if(a[i].v==x) return a[i].c;
		a[++cnt]=(node){-1,lnk[h],x},lnk[h]=cnt;return a[cnt].c;
	}
};
HMAP<100007,30005> mp;
// unordered_map<long long,int> mp;
int mb;
// array<int,2> lstq={-1,-1};
// int lsta=-1;
int qry(int l,int r){
	// all++;
	long long h=l*mb+r;
	int&res=mp[h];
	if(res!=-1) return res;
	return res=query(l,r);
	// if(mp.count(h)) return mp[h];
	// return mp[h]=query(l,r);
	// if(lstq==array<int,2>{l,r}) return lsta;
	// lstq=array<int,2>{l,r};return lsta=query(l,r);
}
int SUB,T;
void init(int c,int t) {
	SUB=c,T=t;
	return ;
}
vector<int> perm(int n){
	mp.clear();mb=n;
	vector<int> ans(n);
	vector<int> bin;
	function<int(int,int)> find0=[&](int l,int r)->int {
		if(l==r) return l;
		int mid=(l+r)>>1;
		if(qry(l,mid)>0) return find0(l,mid);
		return find0(mid+1,r);
	};
	int s=find0(0,n-1);
	ans[s]=0;
	function<void(int,int,int)> solve=[&](int l,int r,int nxt){
		if(nxt==n) return ;
		if(qry(0,r)>=nxt+1){
			int len;for(len=1;0<=l-len;len<<=1) if(qry(l-len,r)>=nxt+1) break;
			function<int(int,int)> find=[&](int l2,int r2)->int {
				if(l2==r2) return l2;
				int mid=(l2+r2)>>1;
				if(qry(mid+1,r)>=nxt+1/*reuse?*/) return find(mid+1,r2);
				return find(l2,mid);
			};
			int pos;
			if(0>l-len) pos=find(0,l-(len>>1));
			else pos=find(l-len,l-(len>>1)-1);
			int nxt2=qry(pos,r);
			ans[pos]=nxt;
			For(i,pos+1,l-1) bin.push_back(i);
			For(i,nxt+1,nxt2-1){
				ans[bin.back()]=i;
				bin.pop_back();
			}
			solve(pos,r,nxt2);
		}
		else{
			int len;for(len=1;r+len<n;len<<=1) if(qry(l,r+len)>=nxt+1) break;
			function<int(int,int)> find=[&](int l2,int r2)->int {
				if(l2==r2) return l2;
				int mid=(l2+r2)>>1;
				if(qry(l,mid)>=nxt+1/*reuse?*/) return find(l2,mid);
				return find(mid+1,r2);
			};
			int pos;
			if(r+len>=n) pos=find(r+(len>>1),n-1);
			else pos=find(r+(len>>1)+1,r+len);
			int nxt2=qry(l,pos);
			ans[pos]=nxt;
			For(i,r+1,pos-1) bin.push_back(i);
			For(i,nxt+1,nxt2-1){
				ans[bin.back()]=i;
				bin.pop_back();
			}
			solve(l,pos,nxt2);
		}
	};
	solve(s,s,1);
	return ans;
}