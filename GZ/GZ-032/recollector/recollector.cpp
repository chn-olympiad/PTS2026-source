//GZ-032 ¹óÑôÒ»ÖÐ Ñî¾ûº­
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5e3+5;
const ll mod=998244353;
int c,T;
int n,tot,head[N],dep[N],cnt;
ll p[N][N],sp,chs[N][2],pp[N],ans,ve[N];
struct qp{
	int to,ne;
}e[N<<1];
void add(int u,int v){
	e[++tot]={v,head[u]};
	head[u]=tot;
}
ll qp(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1)	res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void getp(int rt,int x,int fa){
	if(!x){
		//cout<<rt<<":"<<endl;
		ll sum=0;
		for(int i=1;i<=cnt;i++)	sum+=chs[i][1];
		//cout<<sum<<endl;
		for(int i=1;i<=cnt;i++){
			ll s1=chs[i][1]*qp(sum,mod-2)%mod;
			p[rt][chs[i][1]+1]=(p[rt][chs[i][1]+1]+sp*s1%mod)%mod;
			pp[chs[i][0]]=(pp[chs[i][0]]+sp*s1%mod)%mod;
			//cout<<chs[i][0]<<" "<<chs[i][1]<<":"<<p[rt][chs[i][1]+1]<<" "<<pp[chs[i][0]]<<endl;
		}
		return ;
	}
	int v=e[x].to;
	if(v==fa){
		x=e[x].ne;
		getp(rt,x,fa);
		return ;
	}
	for(int i=1;i<=dep[v];i++){
		if(p[v][i]){
			sp=sp*p[v][i]%mod;
			chs[++cnt][1]=i;
			chs[cnt][0]=v;
			getp(rt,e[x].ne,fa);
			cnt--;
			sp=sp*qp(p[v][i],mod-2)%mod;
		}
	}
}
void dfs(int u,int fa){
	bool sons=0;
	for(int i=head[u];i;i=e[i].ne){
		int v=e[i].to;
		if(v==fa)	continue;
		dfs(v,u);
		dep[u]=max(dep[v]+1,dep[u]);
		sons++;
	}
	if(!sons){
		p[u][1]=dep[u]=1;
		return ;
	}
	sp=1;
	cnt=0;
	getp(u,head[u],fa);
}
void dfs2(int u,int fa){
	for(int i=head[u];i;i=e[i].ne){
		int v=e[i].to;
		if(v==fa)	continue;
		ve[v]=(ve[u]*pp[v]%mod+(ve[u]+1)*((mod+1-pp[v])%mod)%mod)%mod;
		ans=(ans+ve[v])%mod;
		dfs2(v,u);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		for(int i=1;i<=n;i++)
			for(int j=1;j<=dep[i];j++)	p[i][j]=0;
		memset(dep,0,sizeof dep);
		memset(pp,0,sizeof pp);
		memset(ve,0,sizeof ve);
		memset(head,0,sizeof head);
		cnt=0;
		tot=0;
		ans=0;
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			scanf("%d %d",&u,&v);
			add(u,v);
			add(v,u);
		}
		dfs(1,0);
		dfs2(1,0);
		printf("%lld\n",ans);
//		for(int i=1;i<=n;i++){
//			cout<<i<<" "<<ve[i]<<":";
//			for(int j=1;j<=dep[i];j++)	cout<<p[i][j]<<" ";
//			cout<<endl;
//		}
	}
    return 0;
}

//#include<bits/stdc++.h>
//using namespace std;
//#define ll long long
//const int N=5005;
//const ll mod=998244353;
//int c,T;
//int n,tot,head[N];
//ll ln[N],p[N],ve[N],ans;
//struct qp{
//	int to,ne;
//}e[N<<2];
//void add(int u,int v){
//	e[++tot]={v,head[u]};
//	head[u]=tot;
//}
//ll qp(ll a,ll b){
//	ll res=1;
//	while(b){
//		if(b&1)	res=res*a%mod;
//		a=a*a%mod;
//		b>>=1;
//	}
//	return res;
//}
//void dfs(int u,int fa){
//	ln[u]=1;
//	ll sum=0;// sonln sum
//	for(int i=head[u];i;i=e[i].ne){
//		int v=e[i].to;
//		if(v==fa)	continue;
//		dfs(v,u);
//		sum=(sum+ln[v])%mod;
//	}
//	for(int i=head[u];i;i=e[i].ne){
//		int v=e[i].to;
//		if(v==fa)	continue;
//		ll s1=qp(sum,mod-2);
//		ln[u]=(ln[u]+ln[v]*ln[v]%mod*s1%mod)%mod;
//		p[v]=ln[v]*s1%mod;
////		if(u==2){
////			cout<<v<<":"<<ln[u]<<" "<<ln[v]<<" "<<sum<<" "<<s1<<endl;
////		}
//	}
//}
//void dfs2(int u,int fa){
//	for(int i=head[u];i;i=e[i].ne){
//		int v=e[i].to;
//		if(v==fa)	continue;
//		ve[v]=(ve[u]*p[v]%mod+(ve[u]+1)*((mod+1-p[v])%mod)%mod)%mod;
//		ans=(ans+ve[v])%mod;
//		dfs2(v,u);
//	}
//}
//int main(){
//	//freopen("recollector6.in","r",stdin);
//	cin>>c>>T;
//	while(T--){
//		memset(head,0,sizeof head);
//		memset(ln,0,sizeof ln);
//		memset(p,0,sizeof p);
//		memset(ve,0,sizeof ve);
//		tot=0;
//		ans=0;
//		cin>>n;
//		for(int i=1;i<n;i++){
//			int u,v;
//			cin>>u>>v;
//			add(u,v);
//			add(v,u);
//		}
//		dfs(1,0);// ln p
//		dfs2(1,0);// ve
//		cout<<ans<<endl;
//		//for(int i=1;i<=n;i++)	cout<<ln[i]<<" "<<p[i]<<" "<<ve[i]<<endl;
//	}
//    return 0;
//}

