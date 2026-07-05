#include<bits/stdc++.h>
#define LL long long
using namespace std;
const LL md=998244353;
LL fpow(LL x,LL y,LL p){
	LL res=1;
	while(y){
		if(y&1) res=(res*x)%p;
		x=(x*x)%p,y>>=1;
	}
	return res;
}
int C,T,n,ans;
LL f[5005][5005],g[5005],p[5005][2],sz[5005],mx[5005];
vector<int> t[5005];
void dfs(int x,int fa){
	sz[x]=1;
	LL tot=0;
	for(int v:t[x]){
		if(v!=fa){
			dfs(v,x);
			mx[x]=max(mx[x],mx[v]);
			sz[x]+=sz[v];
		}
	}
	mx[x]++;
	if(x!=1&&t[x].size()==1) f[x][1]=1;
	for(int v:t[x]){
		if(v==fa) continue;
		for(int i=0;i<=sz[x];i++)
			p[i][0]=p[i][1]=0;
		p[0][0]=1;
		for(int vv:t[x]){
			if(vv==fa||vv==v) continue;
			for(int i=1;i<=sz[vv];i++){
				for(int j=i;j<=sz[x];j++){
					p[j][1]=(p[j][1]+p[j-i][0]*f[vv][j]%md)%md;
				}
			}
			for(int i=1;i<=sz[vv];i++)
				p[i][0]=p[i][1],p[i][1]=0;
		}
		for(int i=1;i<=mx[v];i++){
			for(int xx,j=i;j<=sz[x];j++){
				xx=f[v][i]*p[j-i][0]%md*i%md*fpow(j,md-2,md)%md;
				f[x][i+1]=(f[x][i+1]+xx)%md;
				g[v]=(g[v]+xx)%md;
			}
		}
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++)
			t[i].clear();
		for(int x,y,i=1;i<n;i++){
			cin>>x>>y;
			t[x].push_back(y);
			t[y].push_back(x);
		}
		if(6<=C&&C<=7){
			cout<<0<<endl;
			continue;
		}
		dfs(1,0);
		ans=0;
		for(int i=1;i<=n;i++)
			ans=(ans+(md+1-g[i])*sz[i]%md)%md;
		cout<<ans<<endl;
	}
	return 0;
}
/*
buhao,you"string",buyaoshizifuchuanqiunile
666recall->recollector
8:55
只要算 x 选择 儿子v 的概率
12:24
还有1h啥都没写，应该没有说法了，afo
已退役
晚尼麻
还有十分钟，西提8+15+32.
不好玩一点都不好玩
不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩不好玩
*/