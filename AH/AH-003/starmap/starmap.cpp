#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define ull unsigned long long
#define pb push_back
#define pii pair<int,int>
#define fi first
#define mkp make_pair
#define se second
#define chkmin(a,b) a=min(a,b)
#define chkmax(a,b) a=max(a,b)
using namespace std;
const int N=505;
int Testid;
int g[N][N],dg[N],ori;
void init(int TestidX,int T){Testid=TestidX;}
int exi[30];
bitset<256> fs[30];
void insert(int x,bitset<256> q){
	for(int i=29;~i;i--)if(x>>i&1){
		if(exi[i])
			x^=exi[i],q^=fs[i];
		else{
			exi[i]=x,fs[i]=q;
			return ;
		}
	}
}
bool check(int x){
	for(int i=29;~i;i--)if(x>>i&1){
		if(exi[i]){
			x^=exi[i];
		}
		else return 0;
	}
	return 1;
}
vector<vector<int> > ans;
void construct(int x){
	ans.clear();
	bitset<256> qry;
	for(int i=29;~i;i--)if(x>>i&1){
		if(exi[i])x^=exi[i],qry^=fs[i];
	}
	for(int s=0;s<256;s++){
		if(qry[s]){
			vector<int> nw;
			for(int i=1;i<=8;i++){
				if(s>>(i-1)&1)nw.pb(i);
			}
			ans.pb(nw);
		}
	}
}
void answer(){
	for(vector<int>& q:ans){
		invert(q);
	}
}
bool rp=0;
void dfs(int pos,int nw,int ct,int tot){
	if(ct<0)return ;
	if(pos+ct>tot)return ;
	if(rp)return ;
	if(pos==tot){
		if(check(nw^ori)){
			rp=1;
			return construct(nw^ori);
		}
	}
	dfs(pos+1,nw|(1<<pos),ct-1,tot);
	dfs(pos+1,nw,ct,tot);
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	if(5<=Testid && Testid<=7){
		vector<pair<int,pii> > res;
		for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++){
			g[i][j]=g[j][i]=1;
		}
		for(int i=0;i<m;i++){
			int x=u[i],y=v[i];
			g[x][y]=g[y][x]=0;
		}
		for(int i=1;i<=n;i++)dg[i]=0;
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)dg[i]+=g[i][j];
		while(p--){
			int nw=0;
			for(int i=1;i<=n;i++)
				if(dg[i]>=2)nw=i;
			if(!nw)break;
			int x=0,y=0;
			for(int i=1;i<=n;i++)if(g[nw][i]){
				if(!x)x=i;
				else if(!y)y=i;
			}
			g[nw][x]=g[x][nw]=0;
			g[nw][y]=g[y][nw]=0;
			if(g[x][y]){
				g[x][y]=g[y][x]=0;
				dg[x]-=2,dg[y]-=2;
			}	
			else g[x][y]=g[y][x]=1;
			dg[nw]-=2;
			res.pb(mkp(nw,mkp(x,y)));
		}
		int ans=0;
		for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j){
			if(!g[i][j])ans++;
		}
		ans>>=1;
		report(ans);
		for(auto v:res){
			vector<int> rep; rep.resize(3);
			rep[0]=v.fi,rep[1]=v.se.fi,rep[2]=v.se.se;
			invert(rep);
		}
		return ;
	}
	if(Testid<=2){
		for(int i=0;i<30;i++)exi[i]=0;
		int idd=0;
		for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++){
			g[i][j]=g[j][i]=idd;
			idd++;
		}
		int tot=n*(n-1)/2;
		ori=0;
		for(int i=0;i<m;i++){
			ori|=(1<<g[u[i]][v[i]]);
		}
		for(int s=0;s<(1<<n);s++)if(__builtin_popcount(s)==k){
			int mk=0;
			for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++){
				if(s>>(i-1)&1)if(s>>(j-1)&1){
					mk^=(1<<g[i][j]);
				}
			}
			bitset<256> qq;
			for(int i=0;i<256;i++)qq[i]=0;
			qq[s]=1;
			insert(mk,qq);
		}
		rp=0;
		for(int i=tot;i;i--){
			dfs(0,0,i,tot);
			if(rp){
				report(i);
				return answer();
			}
		}
	}
	report(n*(n-1)/2);
}
