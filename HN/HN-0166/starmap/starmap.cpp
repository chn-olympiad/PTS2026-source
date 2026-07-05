#include "starmap.h"
using namespace std;
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
const int N=(1<<18);
int a[505][505],sz[1<<18];
void init(int c,int t){
	rep(i,1,N-1)sz[i]=sz[i-(i&(-i))]+1;
}
void Newedge(int x,int y){
	if(x>y)swap(x,y);
	a[x][y]=1;
}
int Calc(int u,int n,int res=0){
	rep(i,1,n)
		if(u&(1<<i-1))
			rep(j,i+1,n)
				if(u&(1<<j-1))
					if(a[i][j])--res;
					else ++res;
	return res;
}
vector<int> caozuo(int u,int n){
	vector<int>t;
	rep(i,1,n)
		if(u&(1<<i-1)){
			t.push_back(i);
			rep(j,i+1,n)
				if(u&(1<<j-1))
					a[i][j]^=1;
		}
	return t;
}
vector<int>s[N];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	int ans=m;int num=0;
	rep(i,1,n)rep(j,1,n)a[i][j]=0;
	rep(i,0,m-1) Newedge(u[i],v[i]);
	for(int i=1;i<=p;i++) {
		int maxn=0,mxs=-10000;
		rep(S,0,(1<<n)-1){
			if(sz[S]==k){
				int c=Calc(S,n);
				if(c>mxs){
					mxs=c,maxn=S;
				}
			}
		}
		if(mxs>=0){
			ans+=mxs;
			s[++num]=caozuo(maxn,n);
		}else break;
	}
	report(ans);
}
