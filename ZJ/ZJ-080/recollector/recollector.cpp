#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010,mod=998244353;
vector<int>v[N];
int c,t,n,fa[N],dep[N],son[N],fin[N],son2[N];
int Elen[N];
queue<int>q;
int read(){
	int x=0,f=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=(x<<3)+(x<<1)+c-'0';
		c=getchar();
	}
	return x*f;
}
int pw(int a,int b){
	int sum=1,c=a;
	while(b){
		if(b&1)sum=sum*c%mod;
		c=c*c%mod;
		b>>=1;
	}
	return sum;
}
int inv(int x){
	return pw(x,mod-2);
}
void dfs(int u,int la){
	son2[u]=1;
	for(auto e:v[u]){
		if(e==la)continue;
		son[u]++;
		fa[e]=u;
		dep[e]=dep[u]+1;
		dfs(e,u);
		son2[u]+=son2[e];
	}
	return;
}
void clear(){
	for(int i=1;i<=n;i++){
		v[i].clear();
		Elen[i]=fa[i]=dep[i]=son[i]=fin[i]=son2[i]=0;
	}
	while(!q.empty())q.pop();
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read();t=read();
	while(t--){
		n=read();
		bool flag=0;
		for(int i=1;i<n;i++){
			int u,e;u=read();e=read();
			v[u].push_back(e);v[e].push_back(u);
			if(!(u==i&&e==i+1))flag=1;
		}
		if(!flag){
			printf("0\n");
			clear();
			continue;
		}
		dfs(1,0);
		for(int i=1;i<=n;i++){
			if(son[i]==fin[i]){
				q.push(i);
				Elen[i]=1;
			}
		}
		int ret=0;
		while(!q.empty()){
			int x=q.front();q.pop();
			fin[fa[x]]++;
			if(son[fa[x]]==fin[fa[x]]){
				Elen[fa[x]]=1;
				int sum=0;
				for(auto e:v[fa[x]]){
					if(e==fa[fa[x]])continue;
					sum+=Elen[e];
				}
				for(auto e:v[fa[x]]){
					if(e==fa[fa[x]])continue;
					Elen[fa[x]]=(Elen[fa[x]]+Elen[e]*Elen[e]%mod*inv(sum)%mod)%mod;
					ret=(ret+(son2[e])*(1+mod-Elen[e]*inv(sum)%mod)%mod)%mod;
				}
				q.push(fa[x]);
			}
		}
		printf("%lld\n",ret);
		ret=0;
		clear();
	}
	return 0;
}