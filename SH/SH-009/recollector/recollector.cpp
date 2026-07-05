#include<bits/stdc++.h>

using namespace std;

ifstream fin("recollector.in");
ofstream fout("recollector.out");
#define cin fin
#define cout fout
#define endl '\n'

using ll=long long;
const int N=5e3+9;
const int mod=998244353;

inline void AddAs(int &x,int y){if((x+=y)>=mod) x-=mod;}
inline void SubAs(int &x,int y){if((x-=y)<0) x+=mod;}
inline void MulAs(int &x,int y){x=1ull*x*y%mod;}
inline int Add(int x,int y){if((x+=y)>=mod) x-=mod;return x;}
inline int Sub(int x,int y){if((x-=y)<0) x+=mod;return x;}
inline int Mul(int x,int y){return 1ull*x*y%mod;}
inline int QPow(int x,int y){
	int res=1;
	while(y){
		if(y&1) MulAs(res,x);
		MulAs(x,x);
		y>>=1;
	}
	return res;
}
inline int Inv(int x){return QPow(x,mod-2);}

vector<int> e[N];
int fa[N],siz[N],h[N],p[N][N],s[N][N],t[N],r[N],inv[N],n,ans;
inline void DFS(int x){
	siz[x]=1,h[x]=1;
	if(e[x].size()<=1) p[x][1]=1;
	
	s[x][0]=1;
	for(int y:e[x]){
		if(y==fa[x]) continue ;
		fa[y]=x;
		DFS(y);

		for(int i=0;i<=siz[x];i++){
			for(int j=1;j<=siz[y];j++) AddAs(t[i+j],Mul(s[x][i],p[y][j]));
		}
		for(int i=0;i<=siz[x]+siz[y];i++) s[x][i]=exchange(t[i],0);

		siz[x]+=siz[y];
		h[x]=max(h[x],h[y]+1);
	}
	for(int y:e[x]){
		if(y==fa[x]) continue ;

		int w=Inv(p[y][h[y]]);
		for(int i=h[y];i<=siz[x]-siz[y]+h[y];i++) r[i]=s[x][i];
		for(int i=siz[x]-siz[y];~i;i--){
			t[i]=Mul(r[i+h[y]],w);
			for(int j=0;j<=h[y];j++) SubAs(r[i+j],Mul(t[i],p[y][j]));
		}

		for(int i=0;i<=siz[x]-siz[y];i++){
			for(int j=1;j<=siz[y];j++){
				int k=Mul(Mul(j,inv[i+j]),Mul(t[i],p[y][j]));
				SubAs(ans,Mul(siz[y],k));
				AddAs(p[x][j+1],k);
			}
			t[i]=0;
		}
	}

	AddAs(ans,siz[x]-1);
}

inline void Solve(){
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}

	for(int i=1;i<=n;i++) inv[i]=Inv(i);

	DFS(1);

	cout<<ans<<endl;

	ans=0;
	for(int i=1;i<=n;i++){
		for(int j=0;j<=siz[i];j++) p[i][j]=s[i][j]=0;
		e[i].clear();
	}
}

signed main(){
	int c,T;
	cin>>c>>T;
	while(T--) Solve();

	return 0;
}