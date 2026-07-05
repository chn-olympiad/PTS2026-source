#include<bits/stdc++.h>
//#define local
#ifndef local
#include "perm.h"
#endif

#ifdef local
int query (int l, int r);
#endif

using namespace std;
const int N=3e5+5,INF=2e9,mod=998244353;
#define rep(i,l,r)	for(int i=(l);i<=(r);i++)
#define atrep(i,l,r)	for(int i=(r);i>=(l);i--)

/*
虽然但是，排列 Mex 是不是等价于前后缀 min
*/
int nowC;
void init(int c, int t) {
	nowC=c;
	return;
}
int a[N],t[N],bl[N];
struct node{
	int val,id;	
}qm[N];
vector<int> perm(int n) {
	vector<int>ans(n);
	rep(i,0,n-1)	ans[i]=-1;
	rep(i,0,n-1)	bl[i]=-1;
	rep(i,0,n-1)	t[i]=0;
	rep(i,0,n-1)	qm[i].val=0,qm[i].id=i;
	int pos=0;
	int minn=INF;
	rep(i,0,n-1){
		int now=query(i+1,n-1);
		bl[i]=now;
		if(now<minn){
			ans[i]=now;
			minn=now;
		}
		if(minn==0){
			pos=i;
			break;
		}
	}
	ans[pos]=0;
	minn=INF;
	rep(i,0,pos-1){
		int now=bl[i];
		if(now<minn){
			ans[i]=now;
			minn=now;
		}
	}
	minn=INF;
	atrep(i,pos+1,n-1){
		int now=query(0,i-1);
		if(now<minn){
			ans[i]=now;
			minn=now;
		}
	}
	rep(i,0,n-1)	t[ans[i]]++;
	qm[0].val=ans[0];
	rep(i,1,pos-1){
		if(ans[i]!=-1){
			qm[i].val=ans[i];
		}else{
			qm[i].val=qm[i-1].val;
		}
	}
	qm[n-1].val=ans[n-1];
	atrep(i,pos+1,n-2){
		if(ans[i]!=-1){
			qm[i].val=ans[i];
		}else{
			qm[i].val=qm[i+1].val;
		}
	}
	sort(qm,qm+n,[&](node x,node y){
		return x.val>y.val;
	});
	int now=n-1;
	rep(i,0,n-1){
		if(ans[qm[i].id]==-1){
			while(t[now]){
				now--;
			}
			t[now]++;
			ans[qm[i].id]=now;
		}
	}
	return ans;
}


#ifdef local
namespace grader {
	int n, m;
	std::vector<int> p;
	int ask(std::vector<int> w) 	{
		std::vector<int> s(n);
		for (int x: w) s[x] = 1;
		for (int i = 0; i < n; i++)
			if (!s[i])
				return i;
		return n;
	}
	int query(int l, int r) {
		if (l < 0 or r > n - 1 or l > r) {
			std::cout << "Invalid operation." << std::endl;
			exit(0);
		}
		m++;
		return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
	}
}
int query (int l, int r) {
	return grader::query(l, r);
}

signed main() {
	int c, t, m = 0;
	std::cin >> c >> t;
	init(c, t);
	for (int i = 1; i <= t; i++) {
		int n;
		std::cin >> n;
		std::vector<int> p(n);
		for (int j = 0; j < n; j++) std::cin >> p[j];
		grader::n = n;
		grader::m = 0;
		grader::p = p;
		auto q = perm(n);
		if (static_cast<int>(q.size()) != n) {
			std::cout << "Invalid operation." << std::endl;
			return 0;
		}
		std::vector<int> f(n);
		for (int j = 0; j < n; j++) {
			if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
				std::cout << "Wrong answer." << std::endl;
				return 0;
			}
			f[q[j]] = 1;
		}
		for (int l = 0; l < n; l++)
			for (int r = l + 1; r < n; r++) {
				int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
				int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
				if (resp != resq) {
					std::cout << "Wrong answer." << std::endl;
					return 0;
				}
			}
		m = std::max(m, grader::m);
	}
	std::cout << "Correct.\n" << m << std::endl;
	return 0;
}
#endif 