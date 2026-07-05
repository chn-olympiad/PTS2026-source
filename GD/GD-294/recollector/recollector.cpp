#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5007,mod=998244353;
int C,T,n,x,y,ans;
int inv[N*2],f[N][N],p[N][N],t[N][N],g[N],siz[N],dep[N],mn[N],mx[N],pl[N],w[N];
vector<int>v[N];
void init(int n){
	inv[0]=inv[1]=1;
	for(int i=2;i<=n;i++)
	  inv[i]=(ll)(mod-mod/i)*1ll*inv[mod%i]%mod;
}
int _pow(int x,int y=mod-2){
	int s=1;
	while(y){
		if(y&1) s=(ll)s*x%mod;
		x=(ll)x*x%mod,y>>=1;
	}
	return s;
}
void add(int &x,int y){x=(x+y>=mod?x+y-mod:x+y);}
void del(int &x,int y){x=(ll)(x-y+mod)%mod;}
void dfs(int u,int fa){
	siz[u]=1,dep[u]=dep[fa]+1,mn[u]=n+1,mx[u]=0;
	if(v[u].size()==1&&fa){
		f[u][1]=1,mn[u]=mx[u]=dep[u];
		return ;
	}
	int smn=0;
	p[u][0]=1;
	for(int to:v[u]){
		if(to==fa) continue;
		dfs(to,u);
		mn[u]=min(mn[u],mn[to]),mx[u]=max(mx[u],mx[to]);
		int lst=smn;
		siz[u]+=siz[to],smn+=mn[to]-dep[to]+1;
		for(int i=siz[u];i>=smn;i--){
			g[i]=0;
			//cout<<u<<"@"<<i<<" "<<to<<":";
			for(int j=mn[to]-dep[to]+1;j<=min(mx[to]-dep[to]+1,i);j++)
			  add(g[i],(ll)p[u][i-j]*f[to][j]%mod);//,cout<<j<<" "<<(ll)p[u][i-j]*f[to][j]%mod<<"  ";
			//cout<<endl;
		}
		for(int i=smn;i<=siz[u];i++) p[u][i]=g[i];
		for(int i=lst;i<smn;i++) p[u][i]=0;
		//cout<<u<<":"<<p[u][0]<<" "<<p[u][1]<<" "<<p[u][2]<<endl;
	}
	for(int to:v[u]){
		if(to==fa) continue;
		int lx=mn[to]-dep[to]+1,rx=mx[to]-dep[to]+1,Inv=_pow(f[to][rx]);
		//cout<<"to"<<to<<" "<<lx<<" "<<rx<<endl;
		for(int i=siz[u];i>=smn;i--){
			int sum=p[u][i];
			for(int j=lx;j<=min(rx,i);j++)
		      del(sum,(ll)f[to][j]*t[to][i-j]%mod);
		    if(i>=rx) t[to][i-rx]=(ll)sum*Inv%mod;
		}
		//cout<<to<<":"<<t[to][0]<<" "<<t[to][1]<<" "<<t[to][2]<<endl;
		pl[to]=0;
		for(int i=mn[to]-dep[to]+1;i<=mx[to]-dep[to]+1;i++){//自己链长i 
			int sum=0,s2=0;
			for(int j=smn-lx;j<=siz[u]-i;j++){//其它儿子链和为j 
				add(sum,(ll)t[to][j]*j%mod*inv[i+j]%mod);//落选
				//cout<<"add s2 "<<to<<" "<<i<<" "<<j<<" "<<t[to][j]<<endl;
				add(s2,(ll) t[to][j]*i%mod*inv[i+j]%mod);//入选
			}
		    add(pl[to],(ll)f[to][i]*sum%mod);
		    add(f[u][i+1],(ll)f[to][i]*s2%mod);
		    //cout<<u<<"@"<<to<<" "<<f[to][i]<<" "<<s2<<endl;
		}
	}
	//cout<<u<<":"<<f[u][0]<<" "<<f[u][1]<<" "<<f[u][2]<<endl;
}
void get(int u,int fa){
	w[u]=(ll)(1ll*w[fa]+1ll*pl[u])%mod;
	add(ans,w[u]);
	for(int to:v[u])
	  if(to!=fa) get(to,u);
	for(int i=0;i<=max(siz[fa],siz[u]);i++)
	  f[u][i]=p[u][i]=t[u][i]=0;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>C>>T;
	init(10000);
	while(T--){
		cin>>n,ans=0;
		for(int i=1;i<n;i++){
			scanf("%d%d",&x,&y);
			v[x].push_back(y);
			v[y].push_back(x);
		}
		dfs(1,0);
		get(1,0);
		printf("%d\n",ans);
		for(int i=1;i<=n;i++) v[i].clear();
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
