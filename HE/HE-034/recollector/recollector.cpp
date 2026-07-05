#include<bits/stdc++.h>
using namespace std;
#define ll long long 
//#define int long long 
#define mod 998244353
ll fast(ll x,ll y){
	ll res=1;
	while(y){
		if(y&1){
			res=res*x;
			res=res%mod;
		}
		y=y>>1;
		x=x*x%mod;
	}
	return res;
}
int h[5005],to[10005],nxt[10005],tot;
void add(int x,int y){
	tot++;
	to[tot]=y;
	nxt[tot]=h[x];
	h[x]=tot;
}
int n,m;
ll f[5005];
ll siz[5005];
ll ans;
void dfs(int x,int fa){
	f[x]=0;
	siz[x]=1;
	ll sum=0;
	int y=h[x];
	while(y){
		int t=to[y];
		y=nxt[y];
		if(t==fa){
			continue;	
		}
		dfs(t,x);
		siz[x]+=siz[t];
		sum+=f[t];
		sum%=mod;
	}
	ans+=siz[x]-1;
	ans%=mod;
	ll ny=fast(sum,mod-2);
	y=h[x];
	while(y){
		int t=to[y];
		y=nxt[y];
		if(t==fa){
			continue;	
		}
		ll k=f[t]*ny%mod;
		f[x]+=f[t]*k%mod;
		f[x]%=mod;
		ans-=siz[t]*k%mod;
//		cout<<x<<" "<<t<<"  !"<<sum<<" "<<siz[t]*k%mod<<" "<<siz[t]*k%mod*4%mod<<" "<<siz[t]*k%mod*9%mod<<endl;
		ans%=mod; 
	}
	f[x]=f[x]+1;
	f[x]%=mod;
//	cout<<x<<" "<<f[x]<<" "<<siz[x]<<endl;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	for(ll i=1;i<=1145;i++){
//		cout<<549034400*i%mod<<" "<<i<<endl;
//	}
	int T;
	
	scanf("%d",&T);
	scanf("%d",&T);
	
	while(T--){
		memset(siz,0,sizeof(siz));
		memset(h,0,sizeof(h));
		tot=0;
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			int x,y;
			scanf("%d%d",&x,&y);
			add(x,y); 
			add(y,x); 
		}
		dfs(1,0);
		ans=(ans+mod)%mod;
		printf("%lld\n",ans);
	}
	return 0;
} 

//What can I say?

//5小时成功切了0题

//T1我都切不了是不是菜了 
 
//盲猜紫黑黑  






//塔2。塔2。 
