#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;

#define popc __builtin_popcountll
using ull=unsigned long long;
const int N=5e3+9;

ull b[64];
vector<ull> v[64];
inline void Merge(vector<ull> &x,vector<ull> y){
	map<ull,int> mp;
	for(ull i:x) mp[i]++;
	for(ull i:y) mp[i]++;
	vector<ull> z;
	for(auto p:mp) if(p.second&1) z.push_back(p.first);
	x=z;
}
inline void Insert(ull x,vector<ull> o){
	for(int i=63;~i;i--){
		if(~x>>i&1) continue ;
		if(!b[i]){
			b[i]=x;
			v[i]=o;
			break ;
		}else x^=b[i],Merge(o,v[i]);
	}
}
inline void Build(){
	for(int i=63;~i;i--){
		for(int j=i-1;~j;j--){
			if(b[i]>>j&1){
				b[i]^=b[j];
				Merge(v[i],v[j]);
			}
		}
	}
}
inline void GetMax(ull &x,vector<ull> &o){
	for(int i=63;~i;i--){
		if((x^b[i])>x){
			x^=b[i],Merge(o,v[i]);
		}
	}
}
inline void Clear(){
	for(int i=0;i<64;i++) b[i]=0,v[i].clear();
}

int Tid;
int e[N][N],id[N][N];
mt19937 rng(4649);
void init(int c,int t){Tid=c;}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	if(5<=Tid&&Tid<=7){
		
		queue<pair<int,int>> q;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!e[i][j]) q.push({i,j});
			}
		}

		vector<vector<int>> ans;
		while(q.size()){
			int i=q.front().first,j=q.front().second;
			q.pop();
			if(e[i][j]) continue ;

			int cnt=0;
			for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) cnt+=e[i][j];
			for(int k=1;k<=n;k++){
				if(k==i||k==j) continue ;
				if(!e[k][i]||!e[k][j]){
					e[i][k]^=1,e[k][i]^=1,e[i][j]^=1,e[j][i]^=1,e[k][j]^=1,e[j][k]^=1;
					ans.push_back({i,j,k});
					if(!e[k][i]) q.push({k,i});
					if(!e[k][j]) q.push({k,j});
					break ;
				}
			}
		}

		int cnt=0;
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) cnt+=e[i][j];

		report(cnt);
		for(auto &v:ans) invert(v);
	}else if(Tid<=2){
		int tot=0;
		for(int i=1;i<n;i++){
			for(int j=1;j<=n-i;j++) id[j][i+j]=tot++;
		}
		for(int i=0;i<(1<<n);i++){
			if(popc(i)!=k) continue ;
			vector<int> v;
			for(int j=1;j<=n;j++){
				if(i>>j-1&1) v.push_back(j);
			}
			ull x=0;
			for(int i=0;i<k;i++){
				for(int j=i+1;j<k;j++){
					x|=ull(1)<<id[v[i]][v[j]];
				}
			}
			Insert(x,{ull(i)});
		}
		ull x=0;vector<ull> res;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++) if(e[i][j]) x|=ull(1)<<id[i][j];
		}
		Build();
		GetMax(x,res);

		report(popc(x));
		for(ull x:res){
			vector<int> s;
			for(int i=1;i<=n;i++){
				if(x>>i-1&1) s.push_back(i);
			}
			invert(s);
		}
		Clear();
	}
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) e[i][j]=id[i][j]=0;
}
