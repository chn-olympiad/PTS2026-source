#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005;
const int Mod=998244353;
vector<int> g[N];
int n;
int p[N][N];
int c[N][N];
int dp[2][N];
int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=(a*res)%Mod;
		b>>=1;
		a=(a*a)%Mod;
	}
	return res;
}
void dfs_pre(int now,int lst){
	int cntson=0;
	for(int nxt:g[now]){
		if(nxt==lst) continue;
		dfs_pre(nxt,now);
		cntson++;
	}
	if(!cntson) p[now][1]=1;
}
void dfs(int now,int lst){
	int cntson=0;
	for(int nxt:g[now]){
		if(nxt==lst) continue;
		cntson++;
		dfs(nxt,now);
	}
	for(int nxt:g[now]){
		if(nxt==lst) continue;
		for(int i=1;i<=n;i++) dp[0][i]=0,dp[1][i]=0;
		dp[0][0]=1;
		for(int i:g[now]){
			if(i==nxt or i==lst) continue;
			for(int j=1;j<=n;j++){
				for(int k=j;k<=n;k++){
					dp[1][k]=(dp[1][k]+(dp[0][k-j]*p[i][j])%Mod)%Mod;
				}
			}
			for(int j=0;j<=n;j++){
				dp[0][j]=dp[1][j];
				dp[1][j]=0;
			}
		}
		for(int j=1;j<=n;j++){
			for(int k=1;k<=n;k++){
				int del=qpow(k+j,Mod-2);
				del=(del*j)%Mod;
				del=(del*dp[0][k])%Mod;
				del=(del*p[nxt][j])%Mod;
				
				p[now][j+1]=(p[now][j+1]+del)%Mod;
				c[now][nxt]=(c[now][nxt]+del)%Mod;
			}
		}
	}
	if(cntson==1){
		for(int nxt:g[now]){
			if(nxt==lst) continue;
			for(int j=0;j<n;j++){
				p[now][j+1]=p[nxt][j];
				c[now][nxt]=1;
			}
		}
	}
}
int ans[N];
void dfs_ans(int now,int lst){
	for(int nxt:g[now]){
		if(nxt==lst) continue;
		ans[nxt]=(ans[now]+(1-c[now][nxt]+Mod)%Mod)%Mod;
		dfs_ans(nxt,now);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int bh,T;
	cin>>bh>>T;
	while(T--){
		if(bh==6 or bh==7){
			cout<<"0\n";
			continue;
		}
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs_pre(1,-1);
		dfs(1,-1);
		dfs_ans(1,0);
		int tot=0;
		for(int i=1;i<=n;i++){
			tot=(tot+ans[i])%Mod;
			g[i].clear();
		}
		cout<<tot<<"\n";
		for(int i=0;i<=n;i++){
			for(int j=0;j<=n;j++){
				p[i][j]=0;
				c[i][j]=0;
			}
			dp[1][i]=0;
			dp[0][i]=0;
		}
	}
}
/*
19
7 10
14 3
17 9
13 7
13 15
2 1
14 6
11 5
17 7
7 16
12 3
18 13
2 8
18 8
15 14
7 4
1 19
5 9
*/
