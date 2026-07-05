#include "starmap.h"
#include<bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
#define MP make_pair
#define ep emplace
#define eb emplace_back
#define SZ(x) (int)x.size()
#define ALL(x) x.begin(),x.end()
#define rep(i,j,k) for(int i=j;i<=k;i++)
#define per(i,j,k) for(int i=j;i>=k;i--) 
typedef long long ll;
using namespace std;
bool Mbe;

template<typename T>void chkmax(T&x,T y){if(x<y)x=y;}
template<typename T>void chkmin(T&x,T y){if(y<x)x=y;}
void init(int c, int t) {
    return;
}
const int N=505;
int n,m,K,P,e[N][N],id[N][N];
void invert(std::vector<int> s);
void report(int c);
vector<vector<int>>ans;
set<int>se[N];
void dfs(int u){
	if(SZ(se[u])<2)return;
	int i=*se[u].begin();
	se[u].erase(i),se[i].erase(u);
	int j=*se[u].begin();
	se[u].erase(j),se[j].erase(u);
	ans.eb(vector<int>{u,i,j});
//	if(u==i||u==j||i==j){
//		printf("(%d %d %d)\n",u,i,j);
//		exit(0);
//	}
	if(e[i][j])e[i][j]=e[j][i]=0,e[u][i]=e[u][j]=e[i][u]=e[j][u]=1,se[i].insert(j),se[j].insert(i);
	else se[i].erase(j),se[j].erase(i),e[i][j]=e[u][i]=e[u][j]=e[j][i]=e[i][u]=e[j][u]=1;
	if(SZ(se[u])>=2)dfs(u);
	if(SZ(se[i])>=2)dfs(i);
	if(SZ(se[j])>=2)dfs(j);
}
void Sub1(){
	ans.clear();
	rep(i,1,n)se[i].clear();
	rep(i,1,n)rep(j,1,n)if(i!=j&&!e[i][j]){
		se[i].insert(j);
	}
	rep(i,1,n)if(SZ(se[i])>=2)dfs(i);
	int cnt=0;
	rep(i,1,n)rep(j,i+1,n)cnt+=e[i][j];
	report(cnt);
	for(auto&it:ans)invert(it);
}
int w[30],tot;
bitset<(1<<8)>b[30];
void ins(int x,int i){
	bitset<(1<<8)>tmp;
	tmp.reset(),tmp.set(i);
	rep(i,0,tot-1)if(x>>i&1){
		if(w[i]){
			x^=w[i],tmp^=b[i];
		}else{
			w[i]=x,b[i]=tmp;
			return;
		}
	}
}
int stk[N],val[1<<21];
void Sub2(){
	memset(w,0,sizeof w);
	rep(i,0,28)b[i].reset();
	tot=0;
	int st=0;
	rep(i,1,n)rep(j,i+1,n)id[i][j]=tot++;
	rep(i,1,n)rep(j,i+1,n)if(e[i][j])st|=1<<id[i][j];
	rep(S,0,(1<<n)-1)if(__builtin_popcount(S)==K){
		int T=0;
		rep(i,0,n-1)if(S>>i&1)rep(j,i+1,n-1)if(S>>j&1)T|=1<<id[i+1][j+1];
		ins(T,S);
	}
	int top=0;
	per(i,tot-1,0)if(w[i])stk[top++]=i;
	bitset<(1<<8)>res;res.reset();
	int ansmsk=0,mxcnt=__builtin_popcount(st);
	if(top>21){
		rep(ban,0,tot){
			int now=st,S=0;
			rep(i,0,tot-1){
				int c=!(ban==i);
				if((now>>i&1)!=c&&w[i]){
					now^=w[i],S|=(1<<i);
				}
			}
			if(__builtin_popcount(now)>mxcnt)mxcnt=__builtin_popcount(now),ansmsk=S;
		}
	}else{
		int now=st;
		rep(i,0,top-1)val[1<<i]=w[stk[i]];
		rep(S,1,(1<<top)-1){
			val[S]=val[S^(S&-S)]^val[S&-S];
			if(__builtin_popcount(val[S]^st)>mxcnt){
				mxcnt=__builtin_popcount(val[S]^st);
				ansmsk=S;
			}
		}
	}
	report(mxcnt);
	rep(i,0,top-1)if(ansmsk>>i&1)res^=b[stk[i]];
	rep(S,0,(1<<n)-1)if(res[S]){
		vector<int>vec;
		rep(i,0,n-1)if(S>>i&1)vec.eb(i+1);
		invert(vec);
	}
}
void starmap(int n_, int m_, int k_, int p_, std::vector<int> u_, std::vector<int> v_) {
    memset(e,0,sizeof e);
    n=n_,m=m_,K=k_,P=p_;
    rep(i,0,m-1)e[u_[i]][v_[i]]=e[v_[i]][u_[i]]=1;
    if(K==3)Sub1();
    else if(n<=8)Sub2();
}
