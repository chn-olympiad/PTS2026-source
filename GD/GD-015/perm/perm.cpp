#include "perm.h"
#include <bits/stdc++.h>

#define fo(i,l,r) for(int i(l); i<=(r); ++i)
#define fu(i,l,r) for(int i(l); i<(r); ++i)
#define fd(i,l,r) for(int i(l); i>=(r); --i)

void init(int c, int t) {
	return;
}

namespace MYSOLU {
	using namespace std;
	int n;
	vector<int> solve(int n_) {
		n=n_;
		vector<int> p(n,-1),bz(n,0);
		int l=0,r=n-1,c=n;
		while(l<r) {
			if(p[l]==-1) {
				int d=query(l+1,r);
				if(d==c) ++l;
				else p[l]=d;
				continue;
			}
			if(p[r]==-1) {
				int d=query(l,r-1);
				if(d==c) --r;
				else p[r]=d;
				continue;
			}
			if(p[l]<p[r]) {
				c=p[r];
				--r;
			} else {
				c=p[l];
				++l;
			}
		}
		int x=l;
		p[x]=0;
		fu(i,0,n) if(p[i]!=-1) bz[p[i]]=1;
		vector<int> t;
		fu(i,0,n) if(!bz[i]) t.push_back(i);
		vector<int> s(n,n+1);
		fd(i,n-2,x) s[i]=p[i+1]==-1?s[i+1]:p[i+1];
		fo(i,1,x) s[i]=p[i-1]==-1?s[i-1]:p[i-1];
		vector<pair<int,int>> w;
		fo(i,0,n) if(p[i]==-1) w.emplace_back(s[i],i);
		sort(w.begin(),w.end());
		fu(i,0,w.size()) p[w[i].second]=t[i];
		// fu(i,0,n) assert(p[i]!=-1);
		// fu(i,0,n) cout<<p[i]<<" \n"[i==n-1];
		return p;
	}
}

std::vector<int> perm(int n) {
	return MYSOLU::solve(n);
}

#undef fo
#undef fu
#undef fd