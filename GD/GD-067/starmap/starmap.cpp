#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int N=505,M=72*72;
constexpr int id(int u,int v){
	if(u<v) swap(u,v);
	return (u-1)*(u-2)/2+v-1; 
}
bool stop;
void init(int c, int t){ if(c>=10) stop=true; return; }
int deg[N];
int a[N][N];
int ce;
bitset<M> f[M/2],cur,fin;
void insert(){
	for(int i=cur._Find_first();i<ce;i=cur._Find_next(i)) {
		if(!f[i].test(i)){
			f[i]=cur; return;
		}else{
			cur^=f[i];
		}
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	ce=n*(n-1)/2;
	for(int i=1;i<=n;i++) deg[i]=0;
	for(int i=0;i<m;i++) deg[u[i]]++,deg[v[i]]++;
	vector<int> odd;
	for(int i=1;i<=n;i++) if((deg[i]+(n-1))&1) odd.push_back(i);
	int ans=n*(n-1)/2;
	auto alter=[&](int u,int v){
		// printf("alter %d %d\n",u,v);
		a[u][v]^=1; a[v][u]^=1;
	};
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) a[i][j]=1;
	for(int i=1;i<=n;i++) a[i][i]=0;
	// for(int i:odd) printf("%d ",i); puts("");
	if(k&1){
		for(int i=0;i<odd.size();i+=2){
			alter(odd[i],odd[i+1]);
			ans--;
		}
	}
	if(k*(k-1)/2%2==0&&m%2!=ans%2){
		if(k%2==0){
			alter(1,2);
			ans--;
			goto found;
		}
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(!a[i][j]){
			int k=1; while(k==i||k==j) k++;
			alter(i,j); alter(i,k); alter(j,k);
			ans--; goto found;
		}
		alter(1,2); alter(2,3); alter(1,3);
		ans-=3;
		found:;
	}
	report(ans);
	for(int i=0;i<m;i++) alter(u[i],v[i]);
	if(k==3){
		for(int i=2;i<=n;i++) for(int j=i+1;j<=n;j++) if(a[i][j]) invert({1,i,j});
		return;
	}
	if(stop) return;
	for(int i=0;i<ce;i++) f[i].reset();
	int idc=M-1;
	vector<int> s;
	auto found=[&](){
		assert(s.size()==k);
		cur.reset();
		for(int i=0;i<k;i++) for(int j=i+1;j<k;j++) cur.set(id(s[i],s[j]));
		cur.set(idc--);
		insert();
	};
	for(int i=1;i<=k+2;i++) for(int j=i+1;j<=k+2;j++){
		s.clear();
		for(int x=1;x<=k+2;x++) if(x!=i&&x!=j) s.push_back(x);
		found();
	}
	for(int i=k+3;i<=n;i++){
		for(int j=1;j<=k;j++){
			s.clear();
			for(int x=1;x<=k;x++) if(x!=j){
				s.push_back(x);
			}
			s.push_back(i);
			found();
		}
		for(int j=k+1;j<i;j++){
			s.clear();
			for(int x=1;x<=k-2;x++) s.push_back(x);
			s.push_back(i); s.push_back(j);
			found();
		}
	}
	fin.reset();
	for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(a[i][j]) fin.set(id(i,j));
	for(int i=0;i<ce;i++) if(fin.test(i)){
		if(!f[i].test(i)) return;
		fin^=f[i];
	}
	idc=M-1;
	auto check=[&](){
		if(fin.test(idc--)) invert(s);
	};
	for(int i=1;i<=k+2;i++) for(int j=i+1;j<=k+2;j++){
		s.clear();
		for(int x=1;x<=k+2;x++) if(x!=i&&x!=j) s.push_back(x);
		check();
	}
	for(int i=k+3;i<=n;i++){
		for(int j=1;j<=k;j++){
			s.clear();
			for(int x=1;x<=k;x++) if(x!=j){
				s.push_back(x);
			}
			s.push_back(i);
			check();
		}
		for(int j=k+1;j<i;j++){
			s.clear();
			for(int x=1;x<=k-2;x++) s.push_back(x);
			s.push_back(i); s.push_back(j);
			check();
		}
	}
}
