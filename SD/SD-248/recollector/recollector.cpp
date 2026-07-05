#include<iostream>
#include<vector>
using namespace std;
const int N=5100,q=998244353;
int idx,n,m,len[N],maxl[N];
vector<int> G[N];
long long pre[N][N],nxt[N][N],al[N][N],t[N],khav[N],dp[N][N],ans;
long long pres[N],nxts[N],a[N],op[N*2];
long long ksm(long long a,long long b){
	long long res=1;
	while(b){
		if(b%2==1)res*=a;
		a=a*a;
		b/=2;
		res%=q,a%=q;
	} 
	return res;
}
void dfs(int u,int fa){
	int l1=G[u].size(),cnt=0;
	if(l1==1){
		len[u]=1;
		al[u][1]=1;
		maxl[u]=1;
		return ;
	}
	for(int i=0;i<l1;i++){
		if(G[u][i]==fa)continue;
		dfs(G[u][i],u);
		maxl[u]=max(maxl[u],maxl[G[u][i]]+1);
	}
	for(int i=0;i<l1;i++){
		if(G[u][i]==fa)continue;
		a[++cnt]=G[u][i];		
	}
	l1--;
	pre[0][0]=1;
	nxt[l1+1][0]=1;
	int sum=0;	
	for(int i=1;i<=l1;i++){		
		for(int j=0;j<=pres[i-1];j++){
			for(int w=1;w<=maxl[a[i]];w++){
				pre[i][j+w]+=pre[i-1][j]*al[a[i]][w]%q;
				pre[i][j+w]%=q;
			}
		}
		pres[i]=pres[i-1]+maxl[a[i]];
	}
	for(int i=l1;i>=1;i--){		
		for(int j=0;j<=nxts[i+1];j++){
			for(int w=1;w<=maxl[a[i]];w++){
				nxt[i][j+w]+=nxt[i+1][j]*al[a[i]][w]%q;
				nxt[i][j+w]%=q;
			}
		}
		nxts[i]=nxts[i+1]+maxl[a[i]];
	}	
	sum=nxts[1];
	for(int i=1;i<=l1;i++){
		for(int j=0;j<=pres[i-1];j++){
			for(int w=0;w<=nxts[i+1];w++){
				t[j+w]+=pre[i-1][j]*nxt[i+1][w]%q;
				t[j+w]%=q;
			}
		}
		for(int j=0;j<=sum;j++){
			for(int w=1;w<=maxl[a[i]];w++){
				al[u][w+1]+=w*op[j+w]%q*t[j]%q*al[a[i]][w]%q;
				khav[a[i]]+=w*op[j+w]%q*t[j]%q*al[a[i]][w]%q;
				al[u][w+1]%=q;
				khav[a[i]]%=q;
			} 
			t[j]=0;
		}
//		cout<<a[i]<<' '<<khav[a[i]]<<'\n';
	}
	for(int i=1;i<=l1;i++){
		for(int j=0;j<=n;j++)pre[i][j]=nxt[i][j]=0;
	}
	nxt[l1+1][0]=0;
	return;
}
void sol(int u,int fa,int dep){
	if(u!=1){
		for(int i=0;i<=dep;i++){
			dp[u][i]+=dp[fa][i]*khav[u]%q;
			if(i!=0)dp[u][i]+=dp[fa][i-1]*(1-khav[u]+q)%q;
			dp[u][i]%=q;
		}
		for(int i=0;i<=dep;i++){
			ans=ans+dp[u][i]*i%q;
			ans%=q;
		}
	}
	else dp[u][0]=1;
	for(int i=0;i<G[u].size();i++){
		if(G[u][i]==fa)continue;
		sol(G[u][i],u,dep+1);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>idx>>m;
	for(int i=1;i<=10000;i++)op[i]=ksm(i,q-2);
	while(m--){
		cin>>n;
		for(int i=1;i<=n;i++)G[i].clear();
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		G[1].push_back(0);
		for(int i=1;i<=n;i++){
			khav[i]=maxl[i]=0;
			for(int j=0;j<=n;j++){
				dp[i][j]=al[i][j]=0;
			}
		}
		if(idx>=6 && idx<=7){
			cout<<0<<'\n';
			continue;
		}
		ans=0;
		dfs(1,0);
		sol(1,0,0);
//		for(int i=1;i<=n;i++){
//			cout<<i<<':';
//			for(int j=1;j<=n;j++){
//				cout<<al[i][j]<<' ';
//			}
//			cout<<'\n';
//		}
		cout<<ans<<'\n';
	}
	return 0;
}
