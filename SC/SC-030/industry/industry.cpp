#include<bits/stdc++.h>
#define il inline __attribute((always_inline))
//#define DBG

#ifdef DBG
#define dbg(...) fprintf(stderr,__VA_ARGS__)
#else
#define dbg(...) void()
#endif

using u32=unsigned int;
using i64=long long;
using u64=unsigned long long;

template<typename T=int>
il T read(){
	T x=0;char c=getchar(),f=0;
	while(c<'0'||'9'<c) f=(c=='-'),c=getchar();
	while('0'<=c&&c<='9') x=x*10+(c&15),c=getchar();
	return f?-x:x;
}

template<typename T>
void print(T x){
	if(x<0) putchar('-'),x=-x;
	if(x>=10) print(x/10),x%=10;
	putchar(x|'0');
}

int subid;

const int N=100010;

std::vector<int> e[N];
int n;

namespace SUB2{
	
	int dep[N],par[N];
	
	void dfs(int u,int p){
		dep[u]=dep[par[u]=p]+1;
		for(auto v:e[u]) if(v!=p) dfs(v,u);
	}
	void solve(){
		int i,s,t,ox,oy,r,res=0;
		int m=read();
		dfs(1,0);
		while(m--){
			s=read();t=read();ox=read();oy=read();r=read();
			if(s==t) res=1;
			else if(ox==0&&oy==0) res=0;
			else if((!ox)||(!oy)) res=1;
			else{
				res=0;
				if(dep[s]<dep[t]) std::swap(s,t);
				while(dep[s]>dep[t]) s=par[s],++res;
				while(s!=t) s=par[s],t=par[t],res+=2;
				res+=1;
			}
			print(res),putchar('\n');
		}
	}
}

namespace SUBn2{
	std::mt19937_64 mt(463);
	int ht[N];
	u64 W[N];
	std::vector<int> buc[N],son[N];
	std::vector<u64> hash[N];
	int dep[N],par[N];
	
	void dfss(int u,int p){
		dep[u]=dep[par[u]=p]+1;
		for(auto v:e[u]) if(v!=p) dfss(v,u);
	}
	
	void dfs(int u,int p){
		ht[u]=0;
		son[u].clear();
		for(auto v:e[u]) if(v!=p)
			dfs(v,u),ht[u]=std::max(ht[v]+1,ht[u]),
			son[u].push_back(v)
			;
		buc[ht[u]].push_back(u);
	}
	int f[2010][2010],rt;
	char vis[N];
	
	struct CMP{
		bool operator ()(int u,int v) const {
			int p=std::min(hash[u].size(),hash[v].size())-1;
			if(hash[u][p]==hash[v][p]) return hash[u].size()>hash[v].size();
			int l=0,r=p,mid;
			while(l<r){
				mid=(l+r)/2;
				if(hash[u][mid]==hash[v][mid]) l=mid+1;
				else r=mid;
			}
			p=l-1;
			return f[rt][son[u][p]]<f[rt][son[v][p]];
		}
	}cmp;
	
	void calc(){
		int h,hh,i,j;
		dfs(rt,0);
		std::vector<int> vec;
		
		for(h=0;!buc[h].empty();++h){
			for(auto u:buc[h]){
				std::sort(son[u].begin(),son[u].end(),[&](int a,int b){
					return f[rt][a]<f[rt][b];
				});
				vec.push_back(u);
			}
			for(auto u:buc[h]){
				hash[u]={1};
//				for(auto v:son[u]) hash[u].push_back(hash[u].back()^(W[f[rt][v]]*hash[u].size()));
				for(auto v:son[u]) hash[u].push_back(hash[u].back()^(hash[v].back()*W[hash[u].size()]));
				
			}
			std::sort(vec.begin(),vec.end(),CMP());
			
			
			for(i=0;i<vec.size();i=j){
				for(j=i;j<vec.size()&&hash[vec[i]].back()==hash[vec[j]].back();++j){
					f[rt][vec[j]]=i+1;
				}
			}
		}
		
		for(i=0;i<n;++i) buc[i].clear();
	}
	
	void solve(){
		int i,j,h,hh,s,t,ox,oy,r,res=0;
		
		for(i=0;i<=n;++i) W[i]=mt();
		
//		for(rt=1;rt<=n;++rt) calc(rt);
		
		int m=read();
		
		dfss(1,0);
		
		while(m--){
			s=read();t=read();ox=read();oy=read();r=read();
			std::vector<int> path,vecX,vecY;
			if(!ox) vecX={s};
			if(!oy) vecY={t};
			if(ox||oy){
				if(dep[s]<dep[t]) std::swap(s,t);
				while(dep[s]>dep[t]) path.push_back(s),s=par[s];
				while(s!=t) path.push_back(s),path.push_back(t),s=par[s],t=par[t];
				path.push_back(s);
			}
			if(ox) vecX=path;
			if(oy) vecY=path;
			
			res=0;
			for(auto x:vecX){
				if(!vis[x]) rt=x,calc(),vis[x]=1;
				for(auto y:vecY) if(f[x][y]<=r) ++res;
			}
			
			print(res),putchar('\n');
			
//			dbg("%d\n",m);
		}
	}
};

namespace SUB1{
	int dep[N],par[N];
	
	void dfss(int u,int p){
		dep[u]=dep[par[u]=p]+1;
		for(auto v:e[u]) if(v!=p) dfss(v,u);
	}
	
	void solve(){
		int i,j,h,hh,s,t,ox,oy,r,res=0,rk;
		for(i=1;i<=n;++i) if(e[i].size()==n-1) break;
		int rt=i;
		
		int m=read();
		
		dfss(1,0);
		
		while(m--){
			s=read();t=read();ox=read();oy=read();r=read();
			std::vector<int> path,vecX,vecY;
			if(!ox) vecX={s};
			if(!oy) vecY={t};
			if(ox||oy){
				if(dep[s]<dep[t]) std::swap(s,t);
				while(dep[s]>dep[t]) path.push_back(s),s=par[s];
				while(s!=t) path.push_back(s),path.push_back(t),s=par[s],t=par[t];
				path.push_back(s);
			}
			if(ox) vecX=path;
			if(oy) vecY=path;
			
			res=0;
			for(auto x:vecX){
				for(auto y:vecY){
					if(x==rt){
						if(y==rt) rk=1;
						else rk=2;
					}else{
						if(y==x) rk=1;
						else if(y==rt) rk=2;
						else rk=3;
					}
					if(rk<=r) ++res;
				}
				
			}
			
			print(res),putchar('\n');
		}
	}
};

int main(){
#ifndef ZIGAO
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
#endif
	
	subid=read();
	
	int i,u,v;
	n=read();
	
	for(i=1;i<n;++i){
		u=read();v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	
//	SUB1::solve();
	if(n<=2000) SUBn2::solve();
	else if(subid==2) SUB2::solve();
	else SUB1::solve();
	
	return 0;
}