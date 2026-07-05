#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD=998244353;
int March7th,t,n,inv[5003],siz[5003];
int qmi(int a,int b,int p){
	int ans=1,tmp=a%p;
	while(b){
		if(b&1) ans=ans*tmp%p;
		tmp=tmp*tmp%p;
		b>>=1;
	}
	return ans;
}
void init(int n){
	for(int i=1;i<=n;i++) inv[i]=qmi(i,MOD-2,MOD);
}
vector<int>len[5003],p[5003];
int he[5003],e[10004],nxt[10004],cnt;
void addedge(int u,int v){
	e[++cnt]=u,nxt[cnt]=he[u],he[u]=cnt;
}
int dp[5003][5003],a[5003],ans[5003];
void dfs(int pos,int fa){
	siz[pos]=1;
	for(int i=he[pos];~i;i=nxt[i]){
		if(e[i]==fa) continue;
		dfs(e[i],pos);
		siz[pos]+=siz[e[i]];
	}
	int cnt=0;
	for(int i=he[pos];~i;i=nxt[i]){
		if(e[i]==fa) continue;
		a[++cnt]=e[i];
	}
	memset(dp[0],0,sizeof(dp[0]));
	dp[0][0]=1;
	for(int i=1;i<=cnt;i++){
		int maxh=0;
		for(int j=1;j<=cnt;j++){
			if(i==j) for(int k=0;k<=maxh;k++) dp[j][k]=dp[j-1][k];
			for(int k=0;k<len[a[j]].size();k++){
				int ln=len[a[j]][k],pb=p[a[j]][k];
				for(int l=0;l<=maxh;l++){
					dp[j][l+ln]=(dp[j][l+ln]+dp[j-1][l]*pb%MOD)%MOD;
					maxh=max(maxh,l+ln);
				}
			}
		}
		for(int j=0;j<len[a[i]].size();j++){
			int ln=len[a[i]][j],pb=p[a[i]][j],sum=0;
			for(int l=0;l<=maxh;l++) ans[a[i]]=(ans[a[i]]+dp[cnt][l]*pb*inv[l+ln]%MOD*ln)%MOD,sum=(sum+dp[cnt][l]*pb*inv[l+ln]%MOD)%MOD;
			len[pos].push_back(ln);
			p[pos].push_back(sum);
		}
	}
}
void get_ans(int pos,int fa){
	for(int i=he[pos];~i;i=nxt[i]){
		if(e[i]==fa) continue;
		ans[e[i]]+=ans[pos];
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>March7th>>t;
	init(5000);
	while(t--){
		cin>>n;
		memset(he,-1,sizeof(he));
		for(int i=1;i<=n;i++){
			int u,v;
			cin>>u>>v;
			addedge(u,v);
			addedge(v,u);
		}
		dfs(1,0);
		get_ans(1,0);
		int sum=0;
		for(int i=1;i<=n;i++) sum+=a[i];
		cout<<sum<<'\n';
	}
	return 0;
}
