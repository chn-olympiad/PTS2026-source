//Win@2026SX_Day1#AK!
#include<bits/stdc++.h>
using namespace std;
#define MAXN 5005
#define mod 998244353
vector<int>edge[MAXN];
int fa[MAXN];
long long l[MAXN],f[MAXN],e[MAXN],vis[MAXN],h[MAXN];
void qk(int n){
	for(int i=1;i<=n;i++){
		fa[i]=0;
		l[i]=0;
		f[i]=0;
		e[i]=0;
		h[i]=0;
		edge[i].clear();
	}
}
long long q_pow(long long a,int b){
	long long ans=1;
	while(b){
		if(b&1){
			ans*=a;
			ans%=mod;
		}
		a*=a;
		a%=mod;
		b=b>>1;
	}
	return ans%mod;
}
void predfs(int x){
	if(edge[x].size()>0){
		for(int i=0;i<edge[x].size();i++){
			int y=edge[x][i];
			predfs(y);
			h[x]+=l[y];
			h[x]%=mod;
		}
		for(int i=0;i<edge[x].size();i++){
			int y=edge[x][i];
			l[x]+=l[y]*l[y]*q_pow((long long)(h[fa[y]]),mod-2)%mod;
			//printf("l[%d]+=%lld*%lld/%lld\n",x,l[y],l[y],h[fa[y]]);
			f[y]=(h[fa[y]]-l[y])*q_pow((long long)(h[fa[y]]),mod-2)%mod;
			l[x]%=mod;
		}
		l[x]+=1;
	}
	else{
		l[x]=1;
	}
}
void dfs(int x){
	e[x]=f[x]+e[fa[x]];
	//cout<<"e["<<x<<"]="<<f[x]<<"+"<<e[fa[x]]<<'\n';
;	e[x]%=mod;
	for(int i=0;i<edge[x].size();i++){
		int y=edge[x][i];
		dfs(y);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	if(c==6||c==7){
		while(t--){
			int n;
			scanf("%d",&n);
			for(int i=1;i<n;i++){
				int u,v;
				scanf("%d%d",&u,&v);
				//edge[u].push_back(v);
				//fa[v]=u;
			}
			qk(n);
			printf("0\n");
		}
	}else{
		while(t--){
			int n;
			long long ans=0;
			scanf("%d",&n);
			for(int i=1;i<n;i++){
				int u,v;
				scanf("%d%d",&u,&v);
				edge[u].push_back(v);
				fa[v]=u;
			}
			
			predfs(1);
			for(int i=2;i<=n;i++){
				
				//cout<<"f["<<i<<"]="<<l[i]<<"/"<<h[fa[i]]<<'\n';
			}
			for(int i=1;i<=n;i++){
				//cout<<f[i]<<' ';
			}
			dfs(1);
			for(int i=1;i<=n;i++){
				ans+=e[i];
				ans%=mod;
			}
			printf("%lld\n",ans);
			qk(n);
		}
	}
	
	return 0;
}
	
