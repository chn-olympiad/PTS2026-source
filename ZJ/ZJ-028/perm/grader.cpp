#include <bits/stdc++.h>
#include "perm.h"

int T;

namespace grader {
	int n, m;
	std::vector<int> p;
	int ask(std::vector<int> w) {
		std::vector<int> s(n);
		for (int x: w) s[x] = 1;
		for (int i = 0; i < n; i++)
			if (!s[i])
				return i;
		return n;
	}
	int query(int l, int r) {
		if (l<0 or r>n-1 or l>r) {
			std::cout<<"Invalid operation (out of range)\n";
			std::cerr<<"Invalid operation on #"<<T<<'\n';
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
	for (T = 1; T <= t; T++) {
		int n;
		std::cin >> n;
		std::vector<int> p(n);
		for (int i = 0; i < n; i++) std::cin >> p[i];
		grader::n = n;
		grader::m = 0;
		grader::p = p;
		auto q = perm(n);
		if (static_cast<int>(q.size()) != n) {
			std::cout<<"Invalid operation (q.size()!=n)\n";
			std::cerr<<"Invalid operation on #"<<T<<'\n';
			return 0;
		}
		std::vector<int> f(n);
		for (int i = 0; i < n; i++) {
			if (q[i]<0 or q[i]>n-1 or f[q[i]]) {
				std::cout<<"Wrong answer (not a permutation)\n";
				std::cout<<"p: ";for(int j=0;j<n;j++)std::cout<<p[j]<<" \n"[j==n-1];
				std::cout<<"q: ";for(int j=0;j<n;j++)std::cout<<q[j]<<" \n"[j==n-1];
				std::cerr<<"Wrong answer on #"<<T<<'\n';
				return 0;
			}
			f[q[i]] = 1;
		}
		for (int l = 0; l < n; l++) for (int r = l + 1; r < n; r++) {
			int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
			int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
			if (resp!=resq) {
				std::cout<<"Wrong answer (resp!=resq)\n";
				std::cout<<"p: ";for(int j=0;j<n;j++)std::cout<<p[j]<<" \n"[j==n-1];
				std::cout<<"q: ";for(int j=0;j<n;j++)std::cout<<q[j]<<" \n"[j==n-1];
				std::cerr<<"Wrong answer on #"<<T<<'\n';
				return 0;
			}
		}
		if (grader::m>n) {
			std::cout<<"Wrong answer (too much operations)\n";
			std::cerr<<"Wrong answer on #"<<T<<'\n';
			return 0;
		}
		m = std::max(m, grader::m);
		std::cout<<"#"<<T<<" passed with "<<grader::m<<" operations.\n";
	}
	std::cout<<"AC. Max:"<<m<<'\n';
	std::cerr<<"AC. Max:"<<m<<'\n';
	return 0;
}