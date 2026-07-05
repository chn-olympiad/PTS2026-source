#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL mod=998244353;
LL ksm(LL a,LL b){
	LL res=1;
	for(;b;a*=a,a%=mod,b>>=1){
		if(b&1)res=res*a%mod;
	}
	return res;
}
LL ny(LL a,LL b){//a*(b^-1)
	return a%mod*ksm(b,mod-2)%mod;
}
vector<int> g[5010];
int ff[5010],lef[5010],gf[5010];
LL f[5010];//x->ff[x] qiwang
LL q[5010][5010];
void dfs(int u,int fa){
	ff[u]=fa;
	for(int i=0;i<g[u].size();i++){
		if(g[u][i]==fa)continue;
		dfs(g[u][i],u);
	}
}
struct node{
	int x;
	LL _q;
};
vector<node> xxx;
void cheng(int u,vector<vector<node> >ve1,int s,vector<int>nums){
	if(s>=ve1.size()){
		LL res=1,tj=0;
		for(int i=0;i<xxx.size();i++){
			res=res*xxx[i]._q%mod;
			tj+=xxx[i].x;
		}
		for(int i=0;i<xxx.size();i++){
			q[u][xxx[i].x+1]=(q[u][xxx[i].x+1]+res*ny(xxx[i].x,tj)%mod)%mod;
			f[nums[i]]=(f[nums[i]]+res*ny(tj-xxx[i].x,tj)%mod)%mod;
		}
//		if(u==1){
//			printf("%lld\n%lld\n%lld\n",q[1][2],q[1][3],q[1][4]);
//		}
		return;
	}
	for(int i=0;i<ve1[s].size();i++){
		xxx.push_back(ve1[s][i]);
		cheng(u,ve1,s+1,nums);
		xxx.pop_back();
	}
}
void zsbl(int u,int fa){
	for(int i=0,r;i<g[u].size();i++){
		r=g[u][i];
		if(r==fa||lef[r]||gf[r])continue;
		zsbl(r,u);
	}
	vector<vector<node> > ve1;
	vector<node> ve;
	vector<int> nums;
	for(int i=0,r;i<g[u].size();i++){
		r=g[u][i];
		if(r==fa)continue;
		nums.push_back(r);
		ve.clear();
		for(int j=1;j<=g[r].size()+lef[r];j++){
//			if(u==2&&r==5)cout<<g[r].size()+lef[r]<<endl;
			if(q[r][j])ve.push_back((node){j,q[r][j]});
		}
		ve1.push_back(ve);
	}
	cheng(u,ve1,0,nums);
	gf[u]=1;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t,n,fg;
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d",&n);
		fg=0;
		memset(ff,0,sizeof ff);
		memset(f,0,sizeof f);
		memset(q,0,sizeof q);
		memset(gf,0,sizeof gf);
		for(int i=0;i<=n;i++)g[i].clear(),lef[i]=1;
		for(int i=1,u,v;i<n;i++){
			scanf("%d%d",&u,&v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(g[1].size()==1&&g[n].size()==1){
			int fg1=0;
			for(int i=2;i<n;i++){
				if(g[i].size()!=2){
					fg1=1;
					break;
				}
			}
			if(!fg1){
				puts("0");
				continue;
			}
		}
		dfs(1,0);
		for(int i=1;i<=n;i++)lef[ff[i]]=0;
		for(int i=1;i<=n;i++){
			if(lef[i])q[i][1]=1;
		}
//		while(fg<n){
//			if(fg==n)break;
//			for(int i=1;i<=n;i++){
//				if(num[i]>=g[i].size()-1){
//					int u=ff[i];
//					zsbl(u,ff[u]);
//				}
//			}
//		}
		zsbl(1,0);
		LL ans=0;
		for(int i=1;i<=n;i++){
			for(int j=i;j!=0;j=ff[j]){
				ans=(ans+f[j])%mod;
			}
		}
		cout<<ans<<endl;
	}
	return 0;
}
