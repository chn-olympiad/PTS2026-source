#include<map>
#include<set>
#include<cmath>
#include<queue>
#include<bitset>
#include<cstdio>
#include<vector>
#include<random>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#define ll long long
using namespace std;
#define cht 998244353
#define IV void
#define her1 20081214
#define ull unsigned long long
#define mem(x,val) memset(x,val,sizeof x)
#define F(i,j,n) for(register int i=j;i<=n;i++)
#define D(i,j,n) for(register int i=j;i>=n;i--)
#define E(i,now) for(register int i=first[now];i;i=e[i].nxt)
#define FL(i,j,n) for(register i64 i=j;i<=n;i++)
#define DL(i,j,n) for(register i64 i=j;i>=n;i--)
#define EL(i,now) for(register i64 i=first[now];i;i=e[i].nxt)
ll read(){
	ll ans=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')ans=ans*10+c-'0',c=getchar();
	return ans*f;
}
#undef ll
#include "assert.h"
mt19937_64 rnd(her1);
#include "functional"
using i64 = int;
const int maxn = 5e2+5;

#include "starmap.h"
void init(int c, int t) {
	return;
}

i64 S,n,k;
bitset<maxn>bit[maxn],tmp;
IV opr(vector<i64>V){
	tmp.reset();
	for(auto x:V)tmp.set(x);
	for(auto x:V)bit[x]^=tmp;
	// cout<<"opr";for(auto x:V)cout<<x<<' ';puts("");
	invert(V);
}
IV tflip(i64 a,i64 b,i64 c){
	vector<i64>V;
	F(i,1,n)if(V.size()<k-2&&i!=a&&i!=b&&i!=c){
		V.push_back(i);
		if(V.size()==k-2)break;
	}
	V.push_back(a);V.push_back(b);opr(V);V.pop_back();V.pop_back();
	V.push_back(a);V.push_back(c);opr(V);V.pop_back();V.pop_back();
}

i64 deg[maxn];
bool vis[maxn];
void starmap(int N, int m, int K, int p, std::vector<int> u,std::vector<int> v) {
	n=N;k=K;
	//init1
	F(i,1,n)deg[i]=0;
	i64 All=n*(n-1)/2,c1=k*(k-1)/2;
	F(i,0,m-1){
		deg[u[i]]++;
		deg[v[i]]++;
	}
	F(i,1,n)bit[i].reset();
	F(i,0,m-1){
		i64 p=u[i],q=v[i];
		bit[p][q]=bit[q][p]=1;
	}

	if(k==3){
		i64 Ans=All,cc=0;
		F(i,1,n)cc+=(n-1-deg[i]&1);
		Ans-=cc/2;
		report(Ans);

		F(i,1,n)vis[i]=0;
		F(p,1,n)F(q,p+1,n)if(!bit[p][q]){
			if(p==1)vis[q]^=1;
			else{
				vis[p]^=1;vis[q]^=1;
				invert({p,q,1});
			}
		}
		vector<i64>nd;
		F(i,2,n)if(vis[i])nd.push_back(i);
		F(i,0,(i64)nd.size()-1)if(i&1)
			invert({1,nd[i],nd[i-1]});
		
		return;
	}

	F(i,1,n)F(j,1,n)bit[i][j]=!bit[i][j];
	auto flip=[&](i64 x,i64 y){
		bit[x].flip(y);
		bit[y].flip(x);
	};
	if(k%2==1){
		F(i,1,n)deg[i]=0;
		F(i,1,n)F(j,i+1,n)if(bit[i][j])
			deg[i]++,deg[j]++;
		i64 Ans=All,cc=0;

		vector<i64>V;
		F(i,1,n)cc+=(deg[i]&1);
		F(i,1,n)if(deg[i]&1)
			V.push_back(i);

		i64 tmp=(All-m&1);
		if(c1%2==1||tmp==((cc/2)&1)){
			Ans-=cc/2;
			report(Ans);
			F(i,0,(i64)V.size()-1)if(i&1)
				flip(V[i-1],V[i]);
			if(tmp!=((cc/2)&1)){
				vector<i64>L;
				F(i,1,k)L.push_back(i);
				opr(L);
			}
		}
		else{
			Ans-=cc/2;
			if(cc==0){
				report(Ans-3);
				flip(1,2);
				flip(2,3);
				flip(1,3);
			}
			else{
				report(Ans-1);

				F(i,2,(i64)V.size()-1)if(i&1)
					flip(V[i-1],V[i]);
				i64 a=V[0],b=V[1];
				F(c,1,n)if(c!=a&&c!=b){
					flip(a,c);
					flip(c,b);
					break;
				}
			}
		}
	}
	else{
		// puts("?");
		if(c1%2==0&&(m&1)!=(All&1)){
			flip(1,2);
			report(All-1);
		}
		else report(All);

		// F(i,1,n)deg[i]=0;
		// F(i,1,n)F(j,i+1,n)if(bit[i][j])
		// 	deg[i]++,deg[j]++;

		// auto mk=[&](i64 x,i64 y){
		// 	vector<i64>V;
		// 	F(i,1,n)if(i!=x&&i!=y&&V.size()<k-1)
		// 		V.push_back(i);
		// 	V.push_back(x);opr(V);V.pop_back();
		// 	V.push_back(y);opr(V);V.pop_back();
		// };
		// vector<i64>V;
		// F(i,1,n)if(deg[i]&1)
		// 	V.push_back(i);
		// F(i,0,(i64)V.size()-1)if(i&1)
		// 	mk(V[i],V[i-1]);
	}
	
	// F(i,1,n)deg[i]=0;
	// i64 cc=0;
	// F(i,1,n)F(j,i+1,n)if(bit[i][j])
	// 	deg[i]++,deg[j]++,cc++;
	// F(i,1,n)assert(deg[i]%2==0);
	// assert(cc%2==0);

	auto print=[&](){
		F(i,1,n)F(j,i+1,n)if(bit[i][j])
			cout<<i<<' '<<j<<endl;
		puts("");
	};
	
	D(i,n,k+3){
		vector<i64>tmp;
		F(j,1,i-1)if(bit[j][i])tmp.push_back(j);
		// assert(tmp.size()%2==0);
		if(tmp.size()%2==0){
			F(j,0,(i64)tmp.size()-1)if(j%2==1)
				tflip(i,tmp[j],tmp[j-1]);
		}
		else{
			vector<i64>nw;
			F(j,1,i-1)nw.push_back(j);
			shuffle(nw.begin(),nw.end(),rnd);
			while(nw.size()>k-1)nw.pop_back();nw.push_back(i);
			opr(nw);
			
			tmp.clear();
			F(j,1,i-1)if(bit[j][i])tmp.push_back(j);
			assert(tmp.size()%2==0);
			F(j,0,(i64)tmp.size()-1)if(j%2==1)
				tflip(i,tmp[j],tmp[j-1]);
		}
	}

	i64 ceg=0;
	F(i,1,k+2)F(j,i+1,k+2)ceg+=bit[i][j];
	if(ceg&1){
		vector<i64>V;
		F(i,1,k)V.push_back(i);
		opr(V);
	}
	if(k%2==0){
		i64 L=k+2;
		F(i,1,L)deg[i]=0;
		F(i,1,L)F(j,i+1,L)if(bit[i][j])
			deg[i]++,deg[j]++;

		auto mk=[&](i64 x,i64 y){
			vector<i64>V;
			F(i,1,L)if(i!=x&&i!=y&&V.size()<k-1)
				V.push_back(i);
			V.push_back(x);opr(V);V.pop_back();
			V.push_back(y);opr(V);V.pop_back();
		};
		vector<i64>V;
		F(i,1,L)if(deg[i]&1)
			V.push_back(i);
		F(i,0,(i64)V.size()-1)if(i&1)
			mk(V[i],V[i-1]);
	}
	// F(i,1,n)F(j,i+1,n)if(bit[i][j])
	// 	cout<<i<<' '<<j<<endl;
	// exit(0);
	//1~k+2


	vector<pair<i64,i64> >sv;
	F(i,1,k+2)F(j,i+1,k+2)if(bit[i][j])
		sv.push_back({i,j});

	for(auto[x,y]:sv){
		vector<i64>nw;
		F(i,1,k+2)if(x!=i&&y!=i)
			nw.push_back(i);
		opr(nw);
	}

	// F(i,1,n)F(j,i+1,n)if(bit[i][j])
	// 	cout<<i<<' '<<j<<endl;
	// exit(0);
}