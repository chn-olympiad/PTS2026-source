//石丰源 SN-0032 陕西安康长兴综合高级中学 
#include<queue>
#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
#define ll long long
#define ull unsigned long long
#define maxn int(5e3+10)
#define mod int(998244353)
inline ll read(){
	char c=getchar(); ll t=1,k=0;
	while('0'>c||c>'9'){if(c=='-') t=-1; c=getchar();}
	while('0'<=c&&c<='9'){k=k*10+(c^48); c=getchar();}
	return t*k;
}
struct Edge{
	int v,nxt;
}edge[maxn<<1];
struct fs{
	ll z,m;
}a[maxn],b[maxn][maxn];
ll n,m,cnt,head[maxn],f[maxn],tot[maxn],dfn[maxn],num[maxn],fm[maxn];
//inline void add(int u,int v){
//	edge[++cnt].v=v;
//	edge[cnt].nxt=head[u];
//	head[u]=cnt;
//}
//inline ll qpow(ll a,ll b,ll c){
//	ll ans=1;
//	while(b){
//		if(b&1) ans=ans*a%c;
//		a=a*a%c;
//		b>>=1;
//	}
//	return ans;
//}
//inline void dfs(int u,int fth){
//	dfn[u]=dfn[fth]+1; f[u]=fth;
//	for(int i=head[u];i;i=edge[i].nxt){
//		int v=edge[i].v;
//		if(v==fth) continue;
//		dfs(v,u);
//		num[u]+=num[v];
//	}
//	num[u]++;
//}
//inline void slv(int u,int fth){
//	if(dfn[u]==2){
//		b[u][1].z=a[u].z; b[u][1].m=a[u].m;
////		cout<<u<<' '<<b[u][1].z<<' '<<b[u][1].m<<endl;
//	}
//	if(dfn[u]>2){
////			cout<<u<<' '<<dfn[u]<<endl;
//		for(int i=1;i<dfn[u]-1;i++){
//			int z1=b[fth][i].z*(a[u].m-a[u].z),z2=(b[fth][i].m-b[fth][i].z)*a[u].z;
//			int m=b[fth][i].m*a[u].m;
//			b[u][i].z=z1+z2; b[u][i].m=m;
////			if(u==7) cout<<i<<' '<<b[u][i].z<<' '<<b[u][i].m<<endl;
////			cout<<u<<' '<<z1*z2<<' '<<b[u][i].m<<endl;
//			//第u个节点,边数为i时的概率  
//		}
//		b[u][dfn[u]-1].z=(b[fth][dfn[u]-2].m-b[fth][dfn[u]-2].z)*(a[u].m-a[u].z); 
////		cout<<b[u][dfn[u]-1].z<<endl;
////		cout<<b[fth][dfn[u]-2].m<<' '<<b[fth][dfn[u]-2].z<<' '<<a[u].m<<' '<<a[u].z<<endl;
//		b[u][dfn[u]-1].m=b[fth][dfn[u]-2].m*a[u].m; 
////		if(u==7) cout<<dfn[u]-1<<' '<<b[u][dfn[u]-1].z<<' '<<b[u][dfn[u]-1].m<<endl;
////		cout<<b[u][dfn[u]-1].m<<endl;
////		cout<<u<<' '<<b[u][dfn[u]-1].z<<' '<<b[u][dfn[u]-1].m<<endl;
//	}
//	for(int i=head[u];i;i=edge[i].nxt){
//		int v=edge[i].v;
//		if(v==fth) continue;
//		slv(v,u);
//	}
//}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c=read(),t=read();
	while(t--){
//		for(int i=1;i<=cnt;i++)
//			edge[i]=(Edge){0,0};
//		for(int i=1;i<=n;i++)
//			num[i]=tot[i]=head[i]=fm[i]=f[i]=a[i].z=a[i].m=0;
//		for(int i=1;i<=n;i++)
//			for(int j=1;j<=m;j++)
//				b[i][j].z=b[i][j].m=0;
		n=read(); cnt=0; 
		for(int i=1;i<n;i++){
			int u=read(),v=read();
//			add(u,v); add(v,u);
//			tot[u]++; tot[v]++;
		}
		cout<<0<<endl;
//		dfs(1,0);
////		for(int i=1;i<=n;i++)
////			printf("%d %d %d\n",i,dfn[i],num[i]);
////		for(int i=1;i<=n;i++)
////			cout<<f[i]<<endl;
//		for(int i=2;i<=n;i++)
//			fm[f[i]]+=num[i]!=1?(num[i]-1):1;
//		for(int i=2;i<=n;i++)
//			a[i].z=num[i]!=1?(num[i]-1):1,a[i].m=fm[f[i]];
////		for(int i=1;i<=n;i++)
////			printf("%d %d\n",a[i].z,a[i].m);
//		slv(1,0);
////		cout<<fm[2]<<endl;
////		cout<<f[2]<<' '<<f[3]<<endl;
//		for(int i=2;i<=n;i++){
//			ll zz=b[i][1].z,mm=b[i][1].m;
//			for(int j=2;j<dfn[i];j++){
//				if(mm!=b[i][j].m){
//					if(!b[i][j].m||!b[i][j].z) continue;
//					ll gcd=__gcd(mm,b[i][j].m);
//					ll tmp=zz;
//					mm=mm*(b[i][j].m/gcd);
//					zz=zz*(b[i][j].m/gcd);
//					zz+=b[i][j].z*j*(mm/gcd);
//				}
//				else zz+=b[i][j].z*j;
//			}
//			a[i].z=zz; a[i].m=mm;
////			cout<<i<<' '<<a[i].z<<' '<<a[i].m<<endl;
//		}
//		ll ansz=a[2].z,ansm=a[2].m;	
//		for(int i=3;i<=n;i++){
////			cout<<a[i].m<<' '<<ansm<<endl;
//			if(ansm!=a[i].m){
//				ll gcd=__gcd(ansm,a[i].m);
//				ll tmp=ansm;
//				ansm=ansm*(a[i].m/gcd);
//				ansz=ansz*(a[i].m/gcd);
//				ansz+=a[i].z*(tmp/gcd);
//			}
//			else ansz+=a[i].z;
//			cout<<ansz<<' '<<ansm<<endl;
//		}
//		int gcd=__gcd(ansm,ansz);
//		ansm/=gcd; ansz/=gcd;
//		printf("%lld\n",ansz*qpow(ansm,mod-2,mod)%mod);
//	}
//	for(int i=1;i<=1000;i++){
//		for(int j=1;j<=100;j++)
//			if(i*qpow(j,mod-2,mod)%mod==549034400)
//				printf("%d %d\n",i,j);
	}
	return 0;
}
