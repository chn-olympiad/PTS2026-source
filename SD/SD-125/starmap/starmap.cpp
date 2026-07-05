#include "starmap.h"

#include<bits/stdc++.h>
using namespace std;

#define deb(a...) [&](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)


void init(int c, int t) {
	return;
}

const int maxn=510;
int n;

bool chk_degok(basic_string<int>degs){
	int n=degs.size();if(!n)return 1;
	sort(degs.begin(),degs.end());
	if(degs[0]<0)return 0;
	if(degs[n-1]==0)return 1;
	int v=degs[n-1];degs.pop_back();
	if(degs.size()<v)return 0;
	for(int i=1;i<=v;++i)
		--degs[n-1 -i];
	return chk_degok(degs);
}

bool gE[maxn][maxn];

int gdeg[maxn],deg[maxn];
int ans;

bool degpar,sumpar;int gsum;

basic_string<int> ok_deg;

void dfs_deg(int i,int sum){
	if(i==n+1){
		if(sumpar && (sum/2%2 != gsum%2))return;
		if(chk_degok(basic_string<int>(deg+1,deg+n+1))){
			ans=max(ans,sum);
			if(ans==sum)ok_deg=basic_string<int>(deg+1,deg+n+1);
		}
		return;
	}
	for(deg[i]=0;deg[i]<n;++deg[i])if(!degpar || deg[i]%2==gdeg[i]%2){
		dfs_deg(i+1,sum+deg[i]);
	}
}

int til;

void ops(basic_string<int> S){
	if(!til)return;
	// assert(S.size()==3);
	// deb(S[0],S[1],S[2]);
	// assert(S[0]!=S[1]&&S[1]!=S[2]&&S[0]!=S[2]);
	invert(vector<int>(S.begin(),S.end()));
	--til;
}


bool E[maxn][maxn];

void gen_grp(basic_string<pair<int,int>>degs){
	int n=degs.size();if(!n)return;
	sort(degs.begin(),degs.end());
	if(degs[0].first<0)assert(0);
	if(degs[n-1].first==0)return;
	auto[v,id]=degs[n-1];degs.pop_back();
	if(degs.size()<v)assert(0);
	for(int i=1;i<=v;++i)
		--degs[n-1 -i].first, 
		E[degs[n-1 -i].second][id]=
		E[id][degs[n-1 -i].second]=1;
	return gen_grp(degs);
}

basic_string<int>eul;
bool vis[maxn];
int cur[maxn];
void mkel(int u){
	for(int&i=cur[u];i<=n;++i)if(E[u][i]){
		E[u][i]=E[i][u]=0;
		mkel(i);
		eul+=u;
	}
}

struct{

bitset<18*17> p[18*17/2];
int eid(int u,int v){
	if(u<v)swap(u,v);
	return u*(u-1)/2+v;
}

uint32_t woc[18*17/2];
bool ins(bitset<18*17>x){
	for(int i=0;i<n*(n-1)/2;++i){
		if(x[i]){
			if(p[i].any()){
				x^=p[i];
			}else{
				p[i]=x;return 1;
			}
		}
	}return 0;
}

void sol(int k){
	memset(p,0,sizeof p);
	int tot=0;
	for(int S=0;S<1<<n;++S)if(__builtin_popcount(S) == k){
		bitset<18*17> cr;
		cr.reset();
		for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(S>>i&1)if(S>>j&1){
			cr[eid(i,j)]=1;
		}
		cr[eid(n-1,n-1)+tot]=1;
		if(ins(cr))woc[tot++]=S;
	}
	bitset<18*17> wnt;wnt.reset();
	for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(E[i+1][j+1])wnt[eid(i,j)]=1;
	for(int i=0;i<eid(n-1,n-1);++i){
		if(wnt[i]){
			wnt^=p[i];
		}
	}
	for(int i=eid(n-1,n-1);i<eid(n-1,n-1)+tot;++i){
		if(wnt[i]){
			basic_string<int>S;
			for(int j=0;j<n;++j)if(woc[i-eid(n-1,n-1)] >> j &1)
				S+=j+1;
			ops(S);
		}
	}
}

void sol_n18(int k){

	basic_string<pair<int,int> > degs;

	for(int i=1;i<=n;++i)degs+={deg[i],i};
	gen_grp(degs);
	for(int i=1;i<=n;++i)
		for(int j=1;j<=n;++j)
			E[i][j]^=gE[i][j];
	sol(k);
}

}lbas;

void sol_k3(){
	// deb("!");
	basic_string<pair<int,int> > degs;

	for(int i=1;i<=n;++i)degs+={deg[i],i};
	gen_grp(degs);
	for(int i=1;i<=n;++i)
		for(int j=1;j<=n;++j)
			E[i][j]^=gE[i][j];
	memset(vis,0,sizeof vis);
	for(int i=1;i<=n;++i)cur[i]=1;
	eul={};
	for(int i=1;i<=n;++i)if(!vis[i])mkel(i);
	int m=eul.size();
	// deb(m,til);
	while(m > 2){
		if(eul[m-1]==eul[m-3]){
			m-=2;eul.pop_back(),eul.pop_back();continue;
		}
		ops({eul[m-1],eul[m-2],eul[m-3]});
		// eul.erase(eul.begin()+m-2);
		eul[m-2]=eul[m-1];eul.pop_back();--m;
	}
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
	std::vector<int> v) {

	::n=n;til=p;

	memset(gdeg,0,sizeof gdeg);
	memset(E,0,sizeof E);
	memset(gE,0,sizeof gE);
	for(int i=0;i<m;++i){
		++gdeg[u[i]],++gdeg[v[i]];
		gE[u[i]][v[i]]=gE[v[i]][u[i]]=1;
	}

		ans=0;
		gsum=m;
		if(k%2==1)degpar=1;
		else degpar=0;

		if(k*(k-1)/2 %2 ==0)sumpar=1;
		else sumpar=0;

	if(n<=8){
		// deb("!");
		dfs_deg(1,0);
		for(int i=1;i<=n;++i)deg[i]=ok_deg[i-1];
		// deb(ans);
		report(ans/2);
	


		return lbas.sol_n18(k);
	}

	if(!degpar && !sumpar){
		report(n*(n-1)/2);
		for(int i=1;i<=n;++i)deg[i]=n-1;
		if(n<=18)return lbas.sol_n18(k);

		return;
	}
	if(!degpar && sumpar){
		for(int i=1;i<=n;++i)deg[i]=n-1;
		int csum=n*(n-1);
		if(csum/2%2 != gsum%2){
			--deg[n],--deg[n-1];csum-=2;
			assert(chk_degok(basic_string<int>(deg+1,deg+n+1)));
		}
		report(csum/2);
		if(n<=18)return lbas.sol_n18(k);

		return;
	}
	if(degpar&&!sumpar){
		int csum=0;
		for(int i=1;i<=n;++i){
			deg[i]=n-1;
			if(gdeg[i]%2!=deg[i]%2)--deg[i];
			csum+=deg[i];
		}
		assert(chk_degok(basic_string<int>(deg+1,deg+n+1)));
		report(csum/2);

		if(k==3){
			return sol_k3();
		}
		if(n<=18)return lbas.sol_n18(k);

		return;
	}
	if(degpar&&sumpar){

		int csum=0;
		for(int i=1;i<=n;++i){
			deg[i]=n-1;
			if(gdeg[i]%2!=deg[i]%2)--deg[i];
			csum+=deg[i];
		}
		
		// deb(csum,gsum,sumpar);
		// for(int i=1;i<=n;++i)
		// 	deb(i,deg[i]);

		while(csum/2 %2 != gsum%2 || !chk_degok(basic_string<int>(deg+1,deg+n+1))){
			*max_element(deg+1,deg+n+1) -= 2;
			csum-=2;
		}
		// assert();
		report(csum/2);
		if(n<=18)return lbas.sol_n18(k);

		return;
	}


	// report(6);
	// invert(std::vector<int>{1, 3});
	// invert(std::vector<int>{1, 4});
	// invert(std::vector<int>{2, 4});
	// invert(std::vector<int>{3, 4});
}
