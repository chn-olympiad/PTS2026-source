#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

#define int long long
#define L(i,l,r) for(int i=(l);i<=(r);i++)
#define R(i,r,l) for(int i=(r);i>=(l);i--)
#define siz(x) ((int)(x).size())
#define me(x,v) memset(x,v,sizeof(x))
#define p(a,b) pair<a,b>
#define ve(a) vector<a>
#define x first
#define y second
//#define wr(...) printf(__VA_ARGS__)
#ifdef DGR
#define dwr(...) printf(__VA_ARGS__)
#define ast(expr) assert(expr)
#else
#define dwr
#define ast
#endif

using sint = signed;
using ll = long long ;

constexpr int N = 3e4+7;

int n;

unsigned long long sd;
unsigned long long rnd() {
	sd=(sd*sd)^(sd*sd*sd);
	sd=(sd<<10)^(sd>>10)^sd;
	return sd;
}


int cid;
void init(sint c,sint t) {
	cid=c;
	srand((int)time(0));
	sd=rand();
	sd*=sd;
}
int cfd,cs,cz;

int zero() {
	int l=0,r=n-1;
	while(l<r) {
		int mid=(l+r)>>1;
		int q=query(l,mid);
		cz++;
		if(q==0) {
			l=mid+1;
		} else {
			r=mid;
		}
	}
	ast(l==r);
	return l;
}

int dire[N],dn;


int fd(int l,int r,int x) {
	if(dire[x]) {
		return dire[x];
	}
	int ret;

	if(dn+1<x) {
		dn=x-1;
	}

	auto right=[&]() {
		ret=query(l,n-1)-1;
		cfd++;
		if(ret>=x) {
			while(1) {
				dire[++dn]=2;
				if(dn==ret) {
					dire[++dn]=1;
					break;
				}
			}
		} else {
			dire[++dn]=1;
		}
	};

	auto left=[&]() {
		ret=query(0,r)-1;
		cfd++;
		if(ret>=x) {
			while(1) {
				dire[++dn]=1;
				if(dn==ret) {
					dire[++dn]=2;
					break;
				}
			}
		} else {
			dire[++dn]=2;
		}
	};

	if(rnd()&1) {
		left();
	} else {
		right();
	}

//	dwr("fd %lld dn %lld\n",x,dn);
	return dire[x];
}

p(int,int) search(int cl,int cr,int d,int x) {
	int step=1;
	while(1) {
		int ql=(d==1)?max(cl-step,0ll):cl;
		int qr=(d==1)?cr:min(cr+step,n-1);
		int ret=query(ql,qr)-1;
		cs++;
		if(step==1&&ret>=x) {
			if(d==1) {
				return {cl-1,ret};
			} else {
				return {cr+1,ret};
			}
		}
		if(ret>=x) {
			ast(step>1);
			step>>=1;
			if(d==1) {
				cl-=step;
				ast(cl>0);
			} else {
				cr+=step;
				ast(cr<n);
			}
			step=1;
			continue;
		}
		step<<=1;
	}
//	int l,r;
//	if(d==1) {
//		l=0,r=cl-1;
//	} else {
//		l=cr+1,r=n-1;
//	}
//	p(int,int) ans;
//	while(l<=r) {
//		int mid=(l+r)>>1;
//		int ret;
//		if(d==1) {
//			ret=query(mid,cr)-1;
//			if(ret>=x) {
//				ans= {mid,ret};
//				l=mid+1;
//			} else {
//				r=mid-1;
//			}
//		} else {
//			ret=query(cl,mid)-1;
//			if(ret>=x) {
//				ans= {mid,ret};
//				r=mid-1;
//			} else {
//				l=mid+1;
//			}
//		}
//	}
//	return ans;
}

ve(sint) ans;
void spec() {
	ans.clear();
	ans.resize(n,0);
	int j=n;
	int lst=n-1;
	for(int i=0; i<j; i++) {
		if(i==n-1) {
			ans[i]=0;
			break;
		}
		ast(i+1<=n-1);
		int ret=query(i+1,n-1);
		while(lst>ret){
			ans[--j]=lst--;
		}
		ans[i]=ret;
		lst--;
	}

}

deque<int> pos;
ve(int) slt,emp;

ve(sint) perm(sint in) {
	n=in;
	if(cid>=11&&cid<=12) {
		spec();
		return ans;
	}

	cfd=cs=cz=0;

	pos.clear(),slt.clear(),emp.clear();
	me(dire,0),dn=0;

	int z=(cid>=9&&cid<=10)?0:zero();
//	dwr("zero at %lld\n",z);
	slt.push_back(0);
	pos.push_back(siz(slt)-1);
	int l,r;
	l=r=z;
	int nxt=1;
	while(nxt<n) {
		int d=fd(l,r,nxt);
//		dwr("%lld on dire %lld\n",nxt,d);
		auto p=search(l,r,d,nxt);
		int t=p.x,ret=p.y;
//		dwr("jmp to %lld at %lld reach %lld\n",nxt,t,ret);
		ast(ret>=nxt);

		if(d==1) {
			L(i,t+1,l-1) {
				slt.push_back(0);
				emp.push_back(siz(slt)-1);
				pos.push_front(siz(slt)-1);
			}
			slt.push_back(nxt);
			pos.push_front(siz(slt)-1);
			l=t;
		} else {
			L(i,r+1,t-1) {
				slt.push_back(0);
				emp.push_back(siz(slt)-1);
				pos.push_back(siz(slt)-1);
			}
			slt.push_back(nxt);
			pos.push_back(siz(slt)-1);
			r=t;
		}

		L(i,nxt+1,ret) {
			ast(!emp.empty());
			int x=emp.back();
			emp.pop_back();
			slt[x]=i;
		}
		nxt=ret+1;
	}
	ans.clear();
	for(int x:pos) {
		ans.push_back(slt[x]);
	}

	dwr("z %lld fd %lld s %lld\n",cz,cfd,cs);

	return ans;
}
