#include"starmap.h"
#include<vector>
using namespace std;
struct Bitset {
	vector<unsigned long long> b;
	Bitset() {b.resize(0);}
	Bitset(int n) {b.resize((n + 63) >> 6);}
	void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
	void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
	int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
	Bitset &operator^=(const Bitset &B) {
		for (unsigned i = 0; i < b.size(); i++)
			b[i] ^= B.b[i];
		return *this;
	}
	Bitset operator^(const Bitset &B) {
		Bitset res = *this; return res ^= B;
	}
	int count() {
		int r = 0;
		for (unsigned i = 0; i < b.size(); i++)
			r += __builtin_popcountll(b[i]);
		return r;
	}
};
void init(int c,int t){
	return;
}
int n;	vector<Bitset> g;
inline int calcdelta(Bitset F) {
	int delta = 0;
	for (int i = 0; i < n; i++)
		if (F.ask(i)) {
			F.reset(i);
			delta += (g[i] ^ F).count() - g[i].count();
		}
	return delta;
}
inline void perform(Bitset F) {
	for (int i = 0; i < n; i++)
		if (F.ask(i)) {
			F.reset(i);
			g[i] ^= F;
		}
	return;
}
struct Pair{
	int delta;	Bitset b;
	bool operator<(Pair x){
		return delta<x.delta;
	}
};
Pair res;
inline void dfs(int u,int cur,Bitset bs){
	if(!u){
		int delta=calcdelta(bs);
		if(res.delta<delta)
			res=(Pair){delta,bs};
		return;
	}
	for(int i=cur;i<=n-u;i++){
		bs.set(i);
		dfs(u-1,i+1,bs);
		bs.reset(i);
	}
	return;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	::n=n;
	g=vector<Bitset>(n,n);
	for(int i=0;i<m;i++)
		g[u[i]-1].set(v[i]-1);
	if((k!=3)&&(n<=18)){
		vector<Bitset> ops;
		while(p--){
			res.delta=-2e9;
			dfs(k,0,Bitset(n));
			if(res.delta<0)
				break;
			ops.emplace_back(res.b);
			perform(res.b);
		}
		int res=0;
		for(int i=0;i<n;i++)
			res+=g[i].count();
		report(res);
		for(Bitset &cur:ops){
			vector<int> op;
			for(int i=0;i<n;i++)
				if(cur.ask(i))
					op.emplace_back(i+1);
			invert(op);
		}
		return;
	}
	vector<int> deg(n);
	for(int i=0;i<n;i++)
		for(int j=i+1;j<n;j++)
			if(g[i].ask(j)){
				deg[i]++;	deg[j]++;
			}
	vector<vector<int>> ops;
	while(p--){
		int pos=-1;
		for(int i=0;i<n;i++)
			if(deg[i]<=n-1-2){
				pos=i;	break;
			}
		if(pos==-1)
			break;
		vector<int> cur{pos};
		for(int i=0;i<pos;i++)
			if(!g[i].ask(pos)){
				cur.emplace_back(i);
				deg[pos]++;	deg[i]++;
				if(cur.size()==3)
					break;
			}
		if(cur.size()<3)
			for(int i=pos+1;i<n;i++)
				if(!g[pos].ask(i)){
					cur.emplace_back(i);
					deg[pos]++;	deg[i]++;
					if(cur.size()==3)
						break;
				}
		int a=cur[1],b=cur[2];
		if(a>b){
			int t=a;	a=b;	b=t;
		}
		if(g[a].ask(b)){
			deg[a]--;	deg[b]--;
		}
		else{
			deg[a]++;	deg[b]++;
		}
		ops.emplace_back(cur);
		Bitset bs(n);
		for(int v:cur)
			bs.set(v);
		perform(bs);
	}
	int res=0;
	for(int i=0;i<n;i++)
		res+=deg[i];
	report(res>>1);
	for(vector<int> &cur:ops){
		for(int &v:cur)
			v++;
		invert(cur);
	}
	return;
}