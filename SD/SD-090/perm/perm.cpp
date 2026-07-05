#include<bits/stdc++.h>
#include "perm.h"
#define fir first
#define se second
using namespace std;
typedef long long ll;
typedef pair<int,int> PII;
namespace LLDXJW{
const int N=3e4+5;
map<PII,int>mp;
int n;
int gt(int l,int r) {
	if(l>r) return 0;
	if(mp.count({l,r})) return mp[{l,r}];
//	cerr<<l<<" "<<r<<endl;
	return mp[{l,r}]=query(l,r);
}
int pl[N];
vector<int>perm(int n_) {
	n=n_;
	mp.clear();
	memset(pl,-1,sizeof(pl));
	mp[{0,n-1}]=n;
	
	int p=n-1;
	while(gt(0,p-1)>0) p--;
	
	pl[0]=p;
	for(int i=p+1;i<n;i++) if(gt(0,i-1)!=gt(0,i)) pl[gt(0,i-1)]=i;
	for(int i=0;i<p;i++) if(gt(i+1,n-1)!=gt(i,n-1)) pl[gt(i+1,n-1)]=i;
	
	vector<int>Ans;
	Ans.resize(n);
	
	queue<int>q;
	for(int i=0;i<n;i++) if(pl[i]==-1) q.push(i);
	
	int l=p,r=p;  
//	cerr<<"p"<<p<<endl;
	for(int i=1;i<n;i++) {
		if(pl[i]!=-1) {
//			cerr<<"hello"<<i<<" "<<pl[i]<<endl;
			if(pl[i]<l) {
				while((--l)>pl[i]) {
					Ans[l]=q.front();
					q.pop();
				}
				Ans[l]=i;
			}
			else {
				while((++r)<pl[i]) {
					Ans[r]=q.front();
					q.pop();
				}
				Ans[r]=i;
			}
		}
//		cerr<<i<<" "<<l<<" "<<r<<endl;
	}
	
//	cerr<<l<<" "<<r<<endl;
//	for(int i=0;i<n;i++) cerr<<pl[i]<<" "; cerr<<endl;
//	cerr<<"Ans"<<endl;
//	for(int i=0;i<n;i++) cerr<<Ans[i]<<" "; cerr<<endl;
	return Ans;
}
}
void init(int c,int t) {	
}
std::vector<int> perm(int n) {
    return LLDXJW::perm(n);
}


/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/
