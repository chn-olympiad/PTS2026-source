#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505;
int n,m,k,p,c,t,a[N][N],d[N];
void init(int _c, int _t){
	c=_c,t=_t;
}
namespace sol1{
	void flip(int x,int y){
		a[x][y]^=1,a[y][x]^=1;
	}
	void add(int x,int y,int z){
		invert({x,y,z});
		flip(x,y),flip(y,z),flip(z,x);
	}
	void solve(){
		for(int i=1;i<=n;i++) d[i]=0;
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++)
			if(a[i][j]) d[i]++;
		vector<int> odd;
		for(int i=1;i<=n;i++) if(d[i]&1) odd.push_back(i);
		report(n*(n-1)/2-(int)(odd.size())/2);
		for(int i=0;i<(int)odd.size();i+=2)
			flip(odd[i],odd[i+1]);
		for(int i=1;i<=n;i++){
			vector<int> edges;
			for(int j=i+1;j<=n;j++){
				if(a[i][j]) edges.push_back(j);
			}
			for(int j=0;j<(int)(edges.size());j+=2){
				add(i,edges[j],edges[j+1]);
			}
		}
	}
}
namespace solan{
	void solve(){
		int an=n*(n-1)/2;
		if(k*(k-1)%4==0&&(n*(n-1)/2-m)%2==1) an--;
		if(k%2==1){
			for(int i=1;i<=n;i++) d[i]=0;
			for(int i=1;i<=n;i++) for(int j=1;j<=n;j++)
				if(a[i][j]) d[i]++;
			int odd=0;
			for(int i=1;i<=n;i++) if(d[i]&1) odd++;
			an=min(an,n*(n-1)/2-odd/2);
		}
		report(an);
	}
}
void starmap(int _n, int _m, int _k, int _p, std::vector<int> _u, std::vector<int> _v){
	n=_n,m=_m,k=_k,p=_p;
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) a[i][j]=0;
	for(int i=0;i<m;i++) a[_u[i]][_v[i]]=a[_v[i]][_u[i]]=1;
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) a[i][j]^=(i!=j);
	if(c>=5&&c<=7) sol1::solve();
	else solan::solve();
}
