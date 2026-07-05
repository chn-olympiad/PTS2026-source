#include<bits/stdc++.h>
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef unsigned __int128 ulll;
typedef double db;
typedef long double ld;
#define fir first
#define sec second
#define pb push_back
#define ppc __builtin_popcountll
using namespace std;

#include"perm.h"

typedef pair<int,int> pii;
const int maxn=3e4+5;

int testid,T;
void init(int __testid,int __T){
	testid=__testid;
	T=__T;
}

int N,p[maxn];
bool vis[maxn];
vector<int> perm(int __N){
	N=__N;

	for(int i=0;i<N;i++) vis[i]=0,p[i]=-1;

	int l=0,r=N-1,L=query(1,N-1),R=-1;
	while(l<r){
		if(L==-1){
			L=query(l+1,r);
		}
		else{
			R=query(l,r-1);
		}
		if(L<R){
			if(!vis[R]){
				p[r]=R;
				vis[R]=1;
			}
			R=-1;
			r--;
		}
		else{
			if(!vis[L]){
				p[l]=L;
				vis[L]=1;
			}
			L=-1;
			l++;
		}
	}
	p[l]=0;
	vis[0]=1;

	vector<pii> vc;
	int lim=p[0];
	for(int i=0;i<l;i++){
		if(p[i]==-1){
			vc.pb({lim,i});
		}
		else{
			lim=p[i];
		}
	}
	lim=p[N-1];
	for(int i=N-1;i>l;i--){
		if(p[i]==-1){
			vc.pb({lim,i});
		}
		else{
			lim=p[i];
		}
	}
	sort(vc.begin(),vc.end());
	for(int i=N-1;i>=0;i--){
		if(!vis[i]){
//			assert(!vc.empty());
			auto t=vc.back();
			vc.pop_back();
			p[t.sec]=i;
		}
	}
//	assert(vc.empty());
	return vector<int>(p,p+N);
}
