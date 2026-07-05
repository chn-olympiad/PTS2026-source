#include<bits/stdc++.h>
#include"starmap.h"
#define ll long long
#define ull unsigned long long
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define mkp make_pair
#define all(x) x.begin(),x.end()
#define SZ(x) ((int)x.size())
#define F(i,a,b) for(int i=(a),i##end=(b);i<=i##end;++i)
#define dF(i,a,b) for(int i=(a),i##end=(b);i>=i##end;--i)
#define inf 1000000000
#define infll 1000000000000000000ll
using namespace std;
template<typename T>inline void chkmax(T&x,const T&y){ x=max(x,y); }
template<typename T>inline void chkmin(T&x,const T&y){ x=min(x,y); }
int testid;
const int maxn=505;
void init(int c,int t){
	testid=c;
}
int deg[maxn],n,m;
bool G[maxn][maxn];
bitset<505>K3G[505];
pii E[maxn];
map<pii,int>mp;
const int NR=30;
bitset<NR>b[NR];
mt19937_64 eng(time(0));
int st[NR];
void starmap(int N, int zsy, int k, int p, std::vector<int> U,std::vector<int> V){
	memset(deg,0,sizeof deg),n=N;
	F(i,1,n)F(j,1,n)G[i][j]=0;
	F(i,0,zsy-1)++deg[U[i]],++deg[V[i]],G[U[i]][V[i]]=G[V[i]][U[i]]=1;
	if(k==2){
		report((n*(n-1))>>1);
		F(u,1,n)F(v,u+1,n)if(!G[u][v]){
			vector<int>S;
			S.push_back(u);
			S.push_back(v);
			invert(S);
		}
		return;
	}
	if(k==3){
		int sum=0;
		F(i,1,n)sum+=((deg[i]&1)==((n-1)&1))?n-1:n-2;
		report(sum>>1);
		vector<int>wdeg(n+1,0);
		F(i,1,n)wdeg[i]=n-1-deg[i];
		F(i,1,n)K3G[i].reset();
		F(i,1,n)F(j,1,n)if(!G[i][j]&&i!=j)K3G[i].set(j);
		while(1){
			int u=0;
			F(i,1,n)if(wdeg[i]>1){
				u=i;
				break;
			}
			if(u==0)break;
			int x=K3G[u]._Find_first();
			int y=K3G[u]._Find_next(x);
			vector<int>S;
			S.push_back(x);
			S.push_back(y);
			S.push_back(u);
			invert(S);
			K3G[u][x]=K3G[u][y]=0;
			K3G[x][u]=K3G[y][u]=0;
			wdeg[u]-=2;
			if(K3G[x].test(y)){
				K3G[x][y]=K3G[y][x]=0,wdeg[x]-=2,wdeg[y]-=2;
			} else K3G[x][y]=K3G[y][x]=1;
		}
		return;
	}
	mp.clear(),m=0;
	F(i,1,n)F(j,i+1,n)mp[{i,j}]=m,E[m]={i,j},++m;
	F(i,0,m-1)b[i].reset();
	auto ins=[&](bitset<NR>x,int s){
		dF(i,m-1,0)if(x.test(i)){
			if(!b[i].test(i))return b[i]=x,st[i]=s,void();
			x^=b[i],s^=st[i];
		}
	};
	vector<pair<bitset<NR>,int>>tmp;
	F(i,0,m-1)st[i]=-1;
	F(s,0,(1<<n)-1)if(__builtin_popcount(s)==k){
		vector<int>vec;
		F(i,0,n-1)if((s>>i)&1)vec.push_back(i+1);
		vector<bool>vis(n+1,0);
		for(int&i:vec)vis[i]=1;
		bitset<NR>x;
		x.reset();
		F(i,1,n)if(vis[i])F(j,i+1,n)if(vis[j])x.set(mp[{i,j}]);
		tmp.push_back({x,s});
		// ins(x,s);
	}
	int res=zsy;
	bitset<NR>iG,cur;
	iG.reset();
	F(i,1,n)F(j,i+1,n)if(G[i][j])iG.set(mp[{i,j}]);
	const int T=200000;
	int mx=n*(n-1)/2;
	vector<int>oper;
	F(_,1,T){
		ull sd=eng();
		mt19937_64 rnd(sd);
		shuffle(all(tmp),rnd),cur=iG;
		F(i,0,SZ(tmp)-1){
			cur^=tmp[i].fi;
			int val=(int)cur.count();
			if(val>res){
				oper.clear();
				F(j,0,i)oper.push_back(tmp[j].se);
				res=val;
			}
			if(res==mx)break;
		}
	}
	report(res);
	for(int&msk:oper){
		vector<int>S;
		F(u,0,n-1)if((msk>>u)&1)S.push_back(u+1);
		invert(S);
	}
}
// g++ grader.cpp B.cpp -o a -std=gnu++14 -O2 -static