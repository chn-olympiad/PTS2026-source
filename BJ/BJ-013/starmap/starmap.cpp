#include<bits/stdc++.h>
#include "starmap.h"
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define _rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;

void init(int c,int t){return ;}

struct Bitset {
	std::vector<uint64_t> b;
	Bitset(int n) {b.resize((n + 63) >> 6);}
	void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
	void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
	int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
	void operator^=(const Bitset &B) {
		for (size_t i = 0; i < b.size(); i++)
		b[i] ^= B.b[i];
	}
	void operator&=(const Bitset &B) {
		for (size_t i = 0; i < b.size(); i++)
		b[i] &= B.b[i];
	}
	int count() {
		int r = 0;
		for (size_t i = 0; i < b.size(); i++)
			r += __builtin_popcountll(b[i]);
		return r;
	}
};
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	vector<Bitset> f,f2;
	f.assign(n,n);
	Bitset tmp(n); 
	rep(i,0,m-1) f[--u[i]].set(--v[i]),f[v[i]].set(u[i]);
	
	srand(12395801);
	const int M=500005;
	vector<int> a(M);
	
	set<int> s;
	
	rep(o,1,500000){
		a[o]=rand()%n;
		while(s.count(a[o])) a[o]=rand()%n;
		s.insert(a[o]);
		if(o>=k) s.erase(a[o-k+1]);
	}
	
	vector<Bitset> ans;
	
	int st=k;
	rep(o,1,k) tmp.set(a[o]);
	
	while(p && st+k-1<M-5){
		Bitset tmp2(n);
		int sum=0;
		rep(o,0,n-1) if(tmp.ask(o)) tmp2=f[o],tmp2&=tmp,sum+=tmp2.count();
		sum>>=1;
		if(sum<=k*(k-1)/4){
			ans.push_back(tmp),p--;
			rep(o,0,n-1) if(tmp.ask(o)) f[o]^=tmp;
		}
		st++,tmp.reset(a[st-k]),tmp.set(a[st]);
		int res=0;
		rep(o,0,n-1){
			if(f[o].ask(o)) f[o].reset(o);
			res+=f[o].count();
		}
	}
	
	int res=0;
	rep(o,0,n-1) res+=f[o].count();
	report(res/2);
	
	for(auto g:ans){
		vector<int> arr;
		rep(o,0,n-1) if(g.ask(o)) arr.push_back(o+1);
		invert(arr);
	}
	
}
