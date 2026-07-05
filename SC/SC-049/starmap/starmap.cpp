#include<iostream>
#include<cstdio>
#include<algorithm>
#include<bitset>
#include<vector>
#include<climits>
#include "starmap.h"
using namespace std;
#define ll long long
#define rnt register int
#define gr getchar
#define pr putchar
#define N 505
#define M 1000000007
inline ll read()
{
	int f=1;
	ll x=0;
	char ch=gr();
	while (ch<'0' || ch>'9') ch=='-'?f=-1,ch=gr():ch=gr();
	while (ch>='0' && ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=gr();
	return x*f;
}
void init(int c,int t)
{
	//what can I say?
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v)
{
	int ans_mx=m;
	bool e[N][N]={0},vis[N][N]={0};
	vector<vector<int>> ans;
	for (rnt i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	if (k==3)
	{
		for (rnt i=1;i<=p;i++)
		{
			int p1,p2,p3,mx=-5;
			for (rnt j=1;j<=n;j++)
				for (rnt k=j+1;k<=n;k++)
					if (!vis[j][k])
					{
						int mx2=-5;
						for (rnt t=k+1;t<=n;t++)
						{
							int sum=(e[j][k]?-1:1)+(e[j][t]?-1:1)+(e[k][t]?-1:1);
							if (sum>mx) p1=j,p2=k,p3=t,mx=sum;
							if (sum>mx2) mx2=sum;
						}
						if (mx2<=0) vis[j][k]=1;
					}
			cout<<i<<"\n";
			if (mx<=0) break;
			e[p1][p2]^=1,e[p1][p3]^=1,e[p2][p3]^=1;
			ans_mx+=mx,ans.emplace_back(vector<int>{p1,p2,p3});
		}
	}
	if (n<=20)
	{
		vector<int> sk;
		for (rnt s=0;s<1<<n;s++)
			if (__builtin_popcount(s)==k)
				sk.emplace_back(s);
		for (rnt i=1;i<=p;i++)
		{
			int mx=-5;
			vector<int> ve_mx;
			for (auto s:sk)
			{
				int sum=0;
				vector<int> ve;
				for (rnt j=0;j<n;j++)
					if (s>>j&1)
						ve.emplace_back(j+1);
				for (rnt i=0;i<k;i++)
					for (rnt j=i+1;j<k;j++)
						sum+=(e[ve[i]][ve[j]]?-1:1);
				if (sum>mx) mx=sum,ve_mx=ve;
			}
			if (mx<=0) break;
			ans_mx+=mx,ans.emplace_back(ve_mx);
			for (rnt i=0;i<k;i++)
				for (rnt j=i+1;j<k;j++)
					e[ve_mx[i]][ve_mx[j]]^=1,e[ve_mx[j]][ve_mx[i]]^=1;
		}
	}
	report(ans_mx);
	for (auto x:ans) 
		invert(x);
}
//#include <bits/stdc++.h>
//#include "starmap.h"
//
//namespace grader {
//	int n, k, p, m, c;
//	struct Bitset {
//		std::vector<uint64_t> b;
//		Bitset(int n) {b.resize((n + 63) >> 6);}
//		void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
//		void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
//		int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
//		void operator^=(const Bitset &B) {
//			for (size_t i = 0; i < b.size(); i++)
//				b[i] ^= B.b[i];
//		}
//		int count() {
//			int r = 0;
//			for (size_t i = 0; i < b.size(); i++)
//				r += __builtin_popcountll(b[i]);
//			return r;
//		}
//	};
//	std::vector<Bitset> B;
//	void ensure(bool expr) {
//		if (!expr) {
//			std::cout << "Invalid operation." << std::endl;
//			exit(0);
//		}
//	}
//	void init() {
//		m = 0;
//		c = -1;
//		B.assign(n, n);
//	}
//	void add(int u, int v) {
//		B[--u].set(--v);
//	}
//	void report(int c) {
//		ensure(grader::c == -1);
//		ensure(0 <= c and c <= n * (n - 1) / 2);
//		grader::c = c;
//	}
//	void invert(const std::vector<int> &s) {
//		
//		ensure(c != -1);
//		ensure(static_cast<int>(s.size()) == k);
//		ensure(m < p);
//		m++;
//		Bitset F(n);
//		for (int i = 0; i < k; i++) {
//			ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
//			F.set(s[i] - 1);
//		}
//		for (int i = 0; i < n; i++)
//			if (F.ask(i)) {
//				F.reset(i);
//				B[i] ^= F;
//			}
//	}
//	void output() {
//		int r = 0;
//		for (int i = 0; i < n; i++)
//			r += B[i].count();
//		std::cout << c << ' ' << (r == c) << std::endl;
//	}
//}
//void report(int c) {
//	grader::report(c);
//}
//void invert(std::vector<int> s) {
//	grader::invert(s);
//}
//
//signed main() {
//	freopen("xx.txt","r",stdin);
//	int c, t;
//	std::cin >> c >> t;
//	init(c, t);
//	for (int i = 1; i <= t; i++) {
//		int n, m, k, p;
//		std::cin >> n >> m >> k >> p;
//		grader::n = n;
//		grader::k = k;
//		grader::p = p;
//		std::vector<int> u(m), v(m);
//		grader::init();
//		for (int j = 0; j < m; j++)
//			std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
//		starmap(n, m, k, p, u, v);
//		grader::output();
//	}
//	return 0;
//}