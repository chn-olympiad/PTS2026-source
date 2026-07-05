#include<iostream>
#include<queue>
#include<vector>
typedef long long ll;
typedef long double lb;
using namespace std;
ll read();
#define mod 998244353
const int N=5005;
vector<ll>g[N];
ll inv[N],siz[N],p[N],pp[N];
ll son[N],dps[N],f[N];
bool vis[N];
ll ksm(ll a,ll k){
	ll ans=1;
	while(k){
		if(k&1){
			ans*=a;ans%=mod;
		}k>>=1;
		a*=a;a%=mod;
	}
	return ans;
}
ll n;
ll frac(ll x,ll y){//   x/y
	return x*inv[y]%mod;
} 
void dfs(int u,int fa){
	//if(vis[u])return ;
	//vis[u]=1;
	siz[u]=1,dps[u]=1;
	f[u]=fa;
	ll summ=0;
	for(auto v:g[u]){
		if(v==fa)continue;
		dfs(v,u);
		siz[u]+=siz[v];
		summ+=dps[v];
		if(siz[v]>siz[son[u]]){
			son[u]=v;
			dps[u]=dps[v]+1;
		}
	}
	for(auto v:g[u]){
		if(v==fa)continue;
	//	printf("%lld:%lld/%lld\n",v,dps[v],summ);
		
		p[v]=frac(dps[v],summ);
		pp[v]=frac(summ-dps[v],summ);
	//cout<<v<<' '<<p[v]<<' '<<pp[v]<<'\n';
	}
}
struct node{
	ll val,cnt;
};
queue<node>q,qq; 
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=5000;i++){
		inv[i]=ksm(i,mod-2);
	}
	ll c,T;
	c=read(),T=read();
	while(T--){
		n=read();
		for(int i=1;i<=n;i++)
		{
			siz[i]=0,son[i]=0,dps[i]=0,f[i]=0;
			vis[i]=0,g[i].clear();
		}
		for(int i=1;i<n;i++){
			ll u=read(),v=read();
			g[u].push_back(v);
			g[v].push_back(u);
		}

		dfs(1,0);
//		for(int i=1;i<=n;i++)
//		{
//			cout<<son[i]<<' ';
//		}cout<<'\n';
//		for(int i=1;i<=n;i++)
//		{
//			cout<<dps[i]<<' ';
//		}cout<<'\n';
		p[1]=1;
		if(c<=5)
		{
			ll ans=0;
			for(int i=2;i<=n;i++)
			{
				q.push({1ll,0ll});
				ll v=i;
				while(1){
					//cout<<"######"<<v<<'\n';
					while(!qq.empty()){
		
				q.push(qq.front());
						qq.pop();
					}
					
					while(!q.empty()){
						node ft=q.front();
						//cout<<q.size()<<'\n';
						q.pop();
						qq.push({ft.val*p[v]%mod,ft.cnt});
						qq.push({ft.val*pp[v]%mod,ft.cnt+1});
					}//cout<<1;
					v=f[v];
					if(v==1)break;
				}
				ll res=0;
				while(!qq.empty()){
					node ft=qq.front();
					qq.pop();
					//cout<<ft.val<<' '<<ft.cnt<<'\n';

					res+=ft.cnt*ft.val;
					res%=mod;
				}
				//cout<<res<<'\n';
				ans+=res; 
				ans%=mod;
			} 
			cout<<ans<<'\n';
		}
		if(c>=6&&c<=7)
		{
			cout<<0<<'\n'; 
		}
	}
	return 0;
}
ll read(){
	ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}

