#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010,mod=998244353;
int C,T,n;
vector<int>a[N];
int inv[N],si[N],ans;
int qm(int a,int b){
	int sum=1;
	while(b){
		if(b&1)sum=sum*a%mod;
		a=a*a%mod;b>>=1;
	}
	return sum;
}
int v[N],cnt;
int mi[N],ma[N],now[N];
int lv[N][N];
inline void suan(int x,int sum,int LV){
	for(int i=1;i<=cnt;i++){
		int y=now[v[i]]*inv[sum]%mod;
		ans+=LV*y%mod*(si[x]-si[v[i]]-1)%mod;
		lv[x][now[v[i]]+1]+=LV*y%mod;
		lv[x][now[v[i]]+1]%=mod;
		mi[x]=min(mi[x],now[v[i]]+1);
		ma[x]=max(ma[x],now[v[i]]+1);
	}
	ans%=mod;
}
void bao(int x,int _,int sum,int LV){
	if(x>cnt){
		suan(_,sum,LV);
		return;
	}
	int y=v[x];
	for(int i=mi[y];i<=ma[y];i++){
		now[y]=i;
		bao(x+1,_,sum+i,LV*lv[y][i]%mod);
	}
}
void dfs(int x,int fa){
	si[x]=1;
	for(int i=0;i<a[x].size();i++){
		int y=a[x][i];
		if(y==fa)continue;
		dfs(y,x);
		si[x]+=si[y];
	}
	for(int i=0;i<a[x].size();i++){
		int y=a[x][i];
		if(y==fa)continue;
		v[++cnt]=y;
	}
	if(!cnt){
		lv[x][1]=1;
		mi[x]=ma[x]=1;
	}
	bao(1,x,0,1);
	for(int i=1;i<=cnt;i++){
		int x=v[i];
		for(int j=mi[x];j<=ma[x];j++){
			lv[x][j]=0;
		}
	}
	cnt=0;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	for(int i=1;i<=5000;i++){
		inv[i]=qm(i,mod-2);
	}
	cin>>C>>T;
	memset(mi,1,sizeof(mi));
	memset(ma,-1,sizeof(ma));
	while(T--){
		cin>>n;ans=0;
		for(int i=1;i<n;i++){
			int x,y;cin>>x>>y;
			a[x].push_back(y);
			a[y].push_back(x);
		}
		dfs(1,0);
		cout<<(ans+mod)%mod<<'\n';
		for(int i=1;i<=n;i++){
			a[i].clear();
			mi[i]=INT_MAX;
			ma[i]=-1;
		}
	}
	return 0;
}
//10:06:64pts