#include <bits/stdc++.h>
#include "perm.h"

namespace grader {
	int n, m;
	std::vector<int> p;
	int ask(std::vector<int> w) {
		std::vector<int> s(n);
		for (int i=0; i<w.size(); i++) s[w[i]] = 1;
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
	int ppp=grader::query(l, r);
	printf("%d %d - %d\n",l,r,ppp);
	return ppp;
}
using namespace std;
#define lc (p<<1)
#define rc (lc|1)
int lpos[200002],rpos[200002],tagl[200002],tagr[200002];
int _;
vector<int> fin;
struct fish{
	int L,R;
};
void init(int c,int t) {
	return;
}
inline void pushdown(int p){
	if(tagl[p]!=-1){
		tagl[lc]=max(tagl[lc],tagl[p]);
		tagl[rc]=max(tagl[rc],tagl[p]);
		lpos[lc]=max(lpos[lc],tagl[p]);
		lpos[rc]=max(lpos[rc],tagl[p]);
		tagl[p]=-1;
	}
	if(tagr[p]!=_+1){
		tagr[lc]=min(tagr[lc],tagr[p]);
		tagr[rc]=min(tagr[rc],tagr[p]);
		rpos[lc]=min(rpos[lc],tagr[p]);
		rpos[rc]=min(rpos[rc],tagr[p]);
		tagr[p]=_+1;
	}
}
inline void build(int p,int l,int r){
	lpos[p]=1;
	rpos[p]=_;
	tagl[p]=-1;
	tagr[p]=_+1; 
	if(l==r) return;
	int mid=(l+r)>>1;
	build(lc,l,mid);
	build(rc,mid+1,r);
	return;
}
inline void modify1(int p,int l,int r,int s,int t,int ldot,int rdot){
	if(s>t) return;
	if(s<=l and r<=t){
		lpos[p]=max(lpos[p],ldot);
		rpos[p]=min(rpos[p],rdot);
		tagl[p]=max(tagl[p],ldot);
		tagr[p]=min(tagr[p],rdot);
		return;
	}
	pushdown(p);
	int mid=(l+r)>>1;
	if(s<=mid) modify1(lc,l,mid,s,t,ldot,rdot);
	if(t>mid) modify1(rc,mid+1,r,s,t,ldot,rdot);
	return;
}
inline void modify2(int p,int l,int r,int s,int ldot,int rdot){
	if(l==r){
		if(ldot>rpos[p]) return;
		if(rdot<lpos[p]) return;
		if(ldot>=lpos[p] and rdot>=rpos[p]){
			rpos[p]=ldot-1;
			return;
		}
		if(ldot<=lpos[p] and rdot<=rpos[p]){
			lpos[p]=rdot+1;
			return;
		}
		return;
	}
	int mid=(l+r)>>1;
	pushdown(p);
	if(s<=mid) modify2(lc,l,mid,s,ldot,rdot);
	else modify2(rc,mid+1,r,s,ldot,rdot);
}
inline fish ask(int p,int l,int r,int s){
	if(l==r) return (fish){lpos[p] ,rpos[p]};
	int mid=(l+r)>>1;
	pushdown(p);
	if(s<=mid) return ask(lc,l,mid,s);
	else return ask(rc,mid+1,r,s); 
	return (fish){1,_};
}
int ex_l,ex_r,pos_0;
inline void solve(int val){
	for(int i=1; i<=_; i++){
		fish flc=ask(1,1,_,i);
		cout<<flc.L<<" "<<flc.R<<"\n"; 
	}
	fish tmp=ask(1,1,_,val);
	if(ex_l<=tmp.L and ex_r>=tmp.R){
		for(int i=tmp.L; i<=tmp.R; i++){
			if(!fin[i-1] and pos_0!=i){
				fin[i-1]=val-1;
				printf("%d -> %d\n",i-1,val-1); 
				return;
			}
		}
		return;
	}
	if(ex_l<=tmp.L or ex_r>=tmp.R){
		int twm=query(ex_l,ex_r);
		modify1(1,1,_,val,twm,ex_l,ex_r);
		modify2(1,1,_,twm+1,ex_l,ex_r); 
		if(twm>=val){
			for(int i=ex_l; i<=ex_r; i++){
				if(!fin[i-1] and pos_0!=i){
					fin[i-1]=val-1;
					printf("%d -> %d\n",i-1,val-1); 
					return;
				}
			}
			return;
		} 
	}
	while(tmp.L<tmp.R){
		tmp=ask(1,1,_,val);
		for(int i=1; i<=_; i++){
			fish flc=ask(1,1,_,i);
			cout<<i<<" "<<flc.L<<" "<<flc.R<<"\n";
		}
		int mid=(tmp.L+tmp.R)>>1;
		if(ex_l>mid) mid++;
		int now_l=min(ex_l,mid), now_r=max(ex_r,mid);
		int twm=query(now_l-1,now_r-1);
		modify1(1,1,_,val,twm,now_l,now_r);
		modify2(1,1,_,twm+1,now_l,now_r); 
	}
	ex_l=min(ex_l,tmp.L);
	ex_r=max(ex_r,tmp.L);
	fin[tmp.L-1]=val-1;
	printf("%d -> %d\n",tmp.L-1,val-1); 
	return;
}
inline void EXECUTION(){
	ex_l=1, ex_r=_;
	while(ex_l<ex_r){
		int ex_mid=(ex_l+ex_r)>>1;
		int twm=query(0,ex_mid-1);
		modify1(1,1,_,1,twm,1,ex_mid);
		if(twm+1<=_) modify2(1,1,_,twm+1,1,ex_mid); 
		if(twm>0) ex_r=ex_mid;
		else ex_l=ex_mid+1;
	}
	fin[ex_l-1]=0;
	return;
}
std::vector<int> perm(int n) {
	fin.clear();
	fin.resize(n);
	_=n;
	build(1,1,n);
	EXECUTION(); // 寻找 0 
	pos_0=ex_l;
	for(int i=2; i<=n; i++)	solve(i);
	for(int i=0; i<fin.size(); i++) cout<<fin[i]<<" ";
	cout<<"\n";
	return fin;
}
signed main() {
//	freopen("perm2.in","r",stdin);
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
		vector<int> q = perm(n);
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