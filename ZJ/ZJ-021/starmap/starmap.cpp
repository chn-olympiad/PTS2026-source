#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int ID;
void init(int _ID,int Ca){
	ID=_ID;
	return;
}
int n,m,k,p,cop,res;
int du[505],d[505];
bitset<505>e[505];
vector<pair<int,int> >_e;
namespace solve1{
	bitset<160> ee,o[50005];
	int oo[50005];
	int id[20][20],tot,cnt;
	mt19937 rd(time(0));
	int ans[50005];
	int mak[50005];
	void solve(){
		tot=0,ee.reset(),cnt=0;
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) id[i][j]=id[j][i]=tot++;
		for(auto x:_e) ee[id[x.first][x.second]]=1;
		for(int i=0;i<(1<<n);i++) if(__builtin_popcount(i)==k){
			cnt++,oo[cnt]=i;
			for(int j=0;j<n;j++) if((i>>j)&1) for(int k=j+1;k<n;k++) if((i>>k)&1){
				o[cnt][id[j+1][k+1]]=1;
			}
		}
		int ma=ee.count();
		for(int i=1;i<=cnt;i++) ans[i]=mak[i]=0;
		int makk=0;
		while(ma<res){
			int t=rd()%cnt+1;
			if((ee^o[t]).count()>ma||rd()%8==0){
				ee^=o[t],ans[t]^=1;
				if(ee.count()>ma){
					ma=ee.count();
					for(int i=1;i<=cnt;i++) mak[i]=ans[i];
				}
			}
		}
		report(ma);
		// cerr<<ma<<" "<<res<<"\n";
		for(int i=1;i<=cnt;i++) if(mak[i]){
			int x=oo[i];
			vector<int>tmp;
			for(int j=0;j<n;j++) if((x>>j)&1) tmp.emplace_back(j+1);
			// for(auto x:tmp) cout<<x<<" ";
			// cout<<"\n";
			invert(tmp);
		}
	}
}
namespace solve2{
	int ee[505][505];
	void work(int u,int v,int w){
		invert({u,v,w});
		int a=ee[u][v]*2-1,b=ee[u][w]*2-1,c=ee[v][w]*2-1;
		du[u]-=a+b,du[v]-=a+c,du[w]-=b+c;
		ee[u][v]^=1,ee[v][u]^=1;
		ee[u][w]^=1,ee[w][u]^=1;
		ee[w][v]^=1,ee[v][w]^=1;
	}
	void solve(){
		for(int i=1;i<=n;i++){
			du[i]=n-1-du[i];
			for(int j=1;j<=n;j++) ee[i][j]=e[i][j]^1;
		}
		report(res);
		while(1){
			int flag=0;
			for(int i=1;i<=n;i++) if(du[i]>=2){
				int u=0,v=0;
				for(int j=1;j<=n;j++) if(j!=i&&ee[i][j]){
					if(u==0) u=j;
					else{v=j;break;}
				}
				work(i,u,v);
				flag=1;break;
			}
			if(!flag) break;
		}
	}
}
void starmap(int N,int M,int K,int P,vector<int>U,vector<int>V){
	n=N,m=M,k=K,p=P,cop=0;
	for(int i=1;i<=n;i++) du[i]=0,e[i].reset();
	_e.clear();
	for(int i=0;i<m;i++){
		du[U[i]]++,du[V[i]]++,e[U[i]][V[i]]=1,e[V[i]][U[i]]=1;
		_e.emplace_back(U[i],V[i]);
	}
	int al=n*(n-1)/2;
	res=al;
	for(int i=1;i<=n;i++) d[i]=n-1;
	if(k&1){
		int cnt=0;
		for(int i=1;i<=n;i++){
			if((n-1-du[i])%2==0) cnt+=n-1,d[i]=n-1;
			else cnt+=n-2,d[i]=n-2;
		}
		res=min(res,cnt/2);
	}
	if((k*(k-1)/2)%2==0&&(res-m)&1){
		res--;
		for(int i=1;i<=n;i++) if(d[i]>=2){d[i]-=2;break;}
	}
	int flag=1;
	for(int i=1;i<=n;i++) if(du[i]%2==0){flag=0;break;}
	if(n%2==0&&k%2==1&&(k*(k-1)/2)%2==0&&(n*(n-1)/2-m)%2==1&&flag){
		// cerr<<n<<" "<<m<<" "<<k<<"\n";
		res-=2;
		for(int i=1;i<=n;i++) if(d[i]>=2){d[i]-=2;break;}
		for(int i=1;i<=n;i++) if(d[i]>=2){d[i]-=2;break;}
	}
	// int cc=0;
	// for(int i=1;i<=n;i++) cc+=d[i];
	// assert(cc%2==0&&cc/2==res);
	if(5<=ID&&ID<=7){solve2::solve();return;}
	if(1<=ID&&ID<=2){solve1::solve();return;}
	report(res);
}