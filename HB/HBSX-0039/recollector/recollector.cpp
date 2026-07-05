#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005;
const int p=998244353;
int qpow(int x,int y){
	int ret=1;
	while(y){
		(y&1)&&((ret*=x)%=p);
		(x*=x)%=p;y>>=1;
	}
	return ret;
}
int inv(int x){
	return qpow(x,p-2);
}
int Div(int x,int y){
	return x*inv(y)%p;
}
int n;vector<int>e[N];
int son[N],fat[N],dep[N];
int siz[N],len[N],sum[N];
void dfs(int u,int f){
	son[u]=0;fat[u]=f;
	siz[u]=len[u]=1;
	dep[u]=dep[f]+1;
	for(int &v: e[u]){
		if(v==f)
			continue;
		dfs(v,u);
		if(siz[v]>siz[son[u]])
			son[u]=v;
		siz[u]+=siz[v];
	}
	//~ cout<<u<<" "<<f<<" ";
	//~ cout<<siz[u]<<" "<<son[u]<<" ";
	sum[u]=0;
	for(int &v: e[u]){
		if(v==f)
			continue;
		sum[u]+=len[v];
	}
	len[u]+=len[son[u]];
	//~ cout<<sum[u]<<" "<<len[u]<<endl;
	return;
}
int calc(int pos){
	int ret=0;
	//~ cout<<pos<<endl;
	for(int i=0;i<(1<<(dep[pos]-1));i++){
		int cur=pos,lst=fat[cur];
		int tmp=1,cnt=0;
		for(int j=0;j<dep[pos]-1;j++){
			int val=len[cur];
			if((i>>j)&1)
				cnt++,val=sum[lst]-val;
			//~ cout<<val<<" "<<sum[lst]<<endl;
			(tmp*=Div(val,sum[lst]))%=p;
			cur=lst,lst=fat[cur];
		}
		(tmp*=cnt)%=p;
		(ret+=tmp)%=p;
		//~ cout<<cnt<<" "<<ret<<endl;
	}
	//~ cout<<endl;
	return ret;
}
void solve1(){
	dfs(1,0);
	//~ for(int i=1;i<=n;i++)
		//~ for(int &j: e[i])
			//~ if(j!=fat[i])
				//~ cout<<i<<" "<<j<<" "<<len[j]<<"/"<<sum[i]<<endl;
	//~ cout<<endl;
	//~ for(int i=1;i<=n;i++)
		//~ cout<<len[i]<<" "<<sum[i]<<endl;
	int ans=0;
	for(int i=2;i<=n;i++)
		(ans+=calc(i))%=p;
	cout<<ans<<"\n";
	//~ cout<<endl;
	return;
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++)
		e[i].clear();
	bool flag=1;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
		flag&=(u+1==v);
	}
	if(flag){
		cout<<"0\n";
		return;
	}
	if(n<=20)
		solve1();
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	int C,T;cin>>C>>T;
	while(T--)
		solve();
	return 0;
}
