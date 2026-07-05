#include"starmap.h"
#include<vector>
#include<string.h>
#include<set>
#include<stdio.h>
#include<array>
#include<random>
#include<time.h>
#define M 505
using namespace std;
int C,n,m,k,p;
void init(int c,int t){C=c;}
bool E[M][M];
namespace Lp3{
set<int> st[M],S;
inline void solve(){
	S.clear();
	vector<array<int,3>> vc;
	for(int i=1;i<=n;++i) st[i].clear();
	int ans=0;
	for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j){
		if(!E[i][j]) st[i].insert(j),st[j].insert(i);
		else ++ans;
	}
	for(int i=1;i<=n;++i) if(st[i].size()>1) S.insert(i);
	while(!S.empty()){
		int x=*S.begin();S.erase(S.begin());
		int y=*st[x].begin();st[x].erase(st[x].begin());++ans;
		int z=*st[x].begin();st[x].erase(st[x].begin());++ans;
		vc.push_back({x,y,z});
		st[y].erase(x),st[z].erase(x);
		auto it=st[y].find(z);
		if(it==st[y].end()) st[y].insert(z),st[z].insert(y),--ans;
		else st[y].erase(it),st[z].erase(y),++ans;
		S.erase(y),S.erase(z);
		if(st[y].size()>1) S.insert(y);
		if(st[z].size()>1) S.insert(z);
		if(st[x].size()>1) S.insert(x);
	}
	report(ans);
	for(auto p:vc) invert({p[0],p[1],p[2]});
}
}
namespace BF{
int e[M];
inline int cal(int S){
	int c=0;
	for(int i=0;i<n;++i) if(S>>i&1) c+=__builtin_popcount(e[i]&S);
	return c;
}
int vc[50000],vt;
bool f[50000];
mt19937_64 rnd(time(0));
inline void solve(){
	for(int i=1;i<=n;++i) for(int j=1;j<=n;++j) if(E[i][j]) e[i-1]|=1<<j-1;
	vt=0;
	for(int i=0;i<(1<<n);++i) if(__builtin_popcount(i)==k) vc[++vt]=i;
	memset(f,0,vt+1);
	int tot=m,w=k*(k-1)/2;
	while(1){
		int mx=0,s=0,id=0;
		for(int i=1;i<=vt;++i){
			int t=w-cal(vc[i]);
			if(t>mx) mx=t,s=vc[i],id=i;
		}
		if(!mx) break;
		tot+=mx,f[id]^=1;
		for(int i=0;i<n;++i) if(s>>i&1) e[i]^=s^(1<<i);
	}
	report(tot);
	for(int i=1;i<=vt;++i) if(f[i]){
		vector<int> v;
		for(int j=0;j<n;++j) if(vc[i]>>j&1) v.push_back(j+1);
		invert(v);
	}
}
};
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	::n=n,::m=m,::k=k,::p=p;
	memset(E,0,sizeof E);
	for(int i=0,x,y;i<m;++i){
		x=u[i],y=v[i];
		if(x>y) swap(x,y);
		E[x][y]=E[y][x]=1;
	}
	if(1<=C&&C<=4) return BF::solve();
	if(5<=C&&C<=7) return Lp3::solve();
}
