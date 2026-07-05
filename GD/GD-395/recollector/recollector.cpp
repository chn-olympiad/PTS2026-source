#include<bits/stdc++.h>
#define ll long long
#define N 5005
#define mod 998244353
#define wk(x) write(x),putchar(' ')
#define wh(x) write(x),putchar('\n')
using namespace std;
ll n,m,k,jk,ans,cnt,tot;
ll head[N],dis[N],vis[N],dep[N];
ll wis[N],f[N][N],g[N][N];
//vector<ll> kis[N];

void read(ll &x){
	x=0;ll ff=1;char ch=getchar();
	while(!(ch>='0'&&ch<='9')) ff=(ch=='-'?-1:ff),ch=getchar();
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+ch-'0',ch=getchar();
	x*=ff;return;
}

void write(ll x){
	if(x<0){x=-x;putchar('-');}
	if(x>=10) write(x/10);
	putchar('0'+(x%10));return;
}

ll ksm(ll x,ll y){
	ll z=1;while(y){
		if(y&1) z=z*x%mod;
		x=x*x%mod;y>>=1;
	}return z;
}

struct P{
	ll nxt,to;
}v[N*2];

void add(ll x,ll y){
	v[++cnt].to=y;v[cnt].nxt=head[x];
	head[x]=cnt;return;
}
//
//void dfs1(ll x,ll y){
//	dep[x]=dep[y]+1;
//	for(ll i=head[x];i;i=v[i].nxt){
//		if(v[i].to==y) continue;
//		dfs1(v[i].to,x);
//	}return;
//}

//void dfs2(ll x,ll y){
//	bool flg=0;ll sum=0;
//	for(ll i=head[x];i;i=v[i].nxt){
//		if(v[i].to==y) continue;
//		flg=1;dfs2(v[i].to,x);
//		vis[x]=dis[v[i].to]?vis[v[i].to]+1:vis[x];
//		sum+=vis[v[i].to]+dis[v[i].to];
//	}
//	if(!flg){f[x][0]=g[x][0]=1;return;}
//	wk(x),wk(vis[x]),wh(sum);
//	for(ll i=head[x];i;i=v[i].nxt){
//		if(v[i].to==y) continue;
//		for(ll j=0;j<=n;j++){
//			(f[x][j]+=f[v[i].to][j]*(sum-vis[v[i].to])%mod*ksm(sum,mod-2)%mod)%=mod;
//			if(j>=1) (f[x][j]+=f[v[i].to][j-1]*vis[v[i].to]%mod*ksm(sum,mod-2)%mod)%=mod;//,wk(x),wk(j),wh(f[x][j]);
//		}
//	}
//	return;
//}
//
//void dfs(ll x){
//	if(x>n){
//		for(ll i=0;i<=n+1;i++) for(ll j=0;j<=n+1;j++) g[i][j]=f[i][j]=0;
//		for(ll i=0;i<=n+1;i++) vis[i]=0;
//		dfs2(1,0);
//		for(ll i=1;i<=n;i++) ans=(ans+f[1][i]*i%mod)%mod;
//		return;
//	}
//	ll flg=1;
//	for(ll i=head[x];i;i=v[i].nxt){
//		if(dep[v[i].to]<dep[x]) continue;
//		flg=0;dis[v[i].to]++;dfs(x+1);dis[v[i].to]--;
//	}
//	if(flg==1) dfs(x+1);
//	return;
//}
void dfs(ll x,ll y){
	dis[x]=1;bool flg=0;ll sum=0;
	for(ll i=head[x];i;i=v[i].nxt){
		if(v[i].to==y) continue;
		flg=1;dfs(v[i].to,x);
		dis[x]=max(dis[x],dis[v[i].to]+1);
		sum+=dis[v[i].to];
	}
	if(!flg){f[x][0]=g[x][0]=1;return;}
	for(ll i=head[x];i;i=v[i].nxt){
		if(v[i].to==y) continue;
		for(ll j=0;j<=n;j++){
			(f[x][j]+=f[v[i].to][j]*(sum-dis[v[i].to])%mod*ksm(sum,mod-2)%mod)%=mod;
			if(j>=1) (f[x][j]+=f[v[i].to][j-1]*dis[v[i].to]%mod*ksm(sum,mod-2)%mod)%=mod;
//			if(j>=1) (f[x][j]+=f[v[i].to][j-1]+f[v[i].to][j-1]*(sum-dis[v[i].to])%mod*ksm(sum,mod-2)%mod)%=mod;
//			(f[x][j]+=f[v[i].to][j]+f[v[i].to][j]*dis[v[i].to]%mod*ksm(sum,mod-2)%mod)%=mod;//,wk(x),wk(j),wh(f[x][j]);
		}
	}
	return;
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	read(jk),read(jk);while(jk--){
		read(n);cnt=0;bool flg=0;
		for(ll i=0;i<=n+1;i++) vis[i]=0,dis[i]=0,head[i]=0;
		for(ll i=0;i<=n+1;i++) for(ll j=0;j<=n+1;j++) g[i][j]=f[i][j]=0;
		for(ll i=1,x,y;i<n;i++){
			read(x),read(y);
			add(x,y),add(y,x);
			if(x!=i||y!=i+1) flg=1;
		}
		if(!flg) wh(0);
		else{
			dfs(1,0);ans=0;
			for(ll i=1;i<=n;i++){
				ans=(ans+f[1][i]*i%mod)%mod;
			}wh(ans);
		}
	}
	return 0;
}/*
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
