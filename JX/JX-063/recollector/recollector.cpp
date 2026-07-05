
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005,mod=998244353;
int C,T,n,h[N],ans[N][N],p[N],P[N][N];
vector<int> e[N];
int dp[N][N];
int qp(int a,int b){
	int res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void clac(int u,int x,int tot,int fa,vector<pair<pair<int,int>,int> >ans){
	if(x>tot){
        int sum=0;
        for(pair<pair<int,int>,int> t:ans){
            sum=(sum+t.first.first)%mod;
        }
        for(pair<pair<int,int>,int> tmp:ans){
            int v=tmp.second;
            pair<int,int> t=tmp.first;
            int p=t.second*t.first%mod*qp(sum,mod-2)%mod;
            (dp[u][t.first+1]+=p)%=mod;
            (P[u][v]+=p)%=mod;
         //   if(u==1&&v==3)cout<<t.first<<' '<<t.second<<' '<<t.first*qp(sum,mod-2)%mod<<' '<<p<<' '<<P[u][v]<<"==============="<<'\n';
        }
        return;
	}
	int v=e[u][x];
	if(v==fa){
        clac(u,x+1,tot,fa,ans);
	}
	else{
        for(int k=1;k<=n;k++){
            if(dp[v][k]==0)continue;
            ans.push_back({{k,dp[v][k]},v});
            clac(u,x+1,tot,fa,ans);
            ans.pop_back();
        }
	}
	return;
}
void dfs(int u,int f){
	h[u]=1;
	if(e[u].size()==1){
		dp[u][1]=1;
		return;
	}
	int sum=0,tot=0;
	for(int v:e[u]){
		if(v==f)continue;
		dfs(v,u);
		h[u]=max(h[u],h[v]+1);
	}
	vector<pair<pair<int,int>,int> > tmp;
	tmp.clear();
	//cout<<u<<":\n";
	clac(u,0,e[u].size()-1,f,tmp);
}
void solve(int u,int f){
    for(int v:e[u]){
        if(v==f)continue;
        for(int l=0;l<=n;l++){
         //   cout<<u<<' '<<v<<' '<<l<<' '<<ans[u][l-1]*(1-P[u][v]+mod)%mod<<' ';
            ans[v][l]=((l<=0?0:(ans[u][l-1]*(1-P[u][v])%mod+mod)%mod) + ans[u][l]*P[u][v]%mod + mod*2)%mod;
         //   cout<<ans[v][l]<<'\n';
        }
        solve(v,u);
    }
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
   // cout<<9*qp(20,mod-2)%mod<<' '<<qp(5,mod-2)<<'\n';
	cin>>C>>T;
	while(T--){
		for(int i=0;i<=n;i++){
            for(int j=0;j<=n;j++)dp[i][j]=0,ans[i][j]=0;
            h[i]=0;
            e[i].clear();
		}
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1,0);
		int sum=0;
		ans[1][0]=1;
		solve(1,0);
	//	for(int i=1;i<=n;i++){
     //       for(int j=0;j<=n;j++)cout<<P[i][j]<<' ';
     //       cout<<'\n';
	//	}
		for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++)sum=(sum+j*ans[i][j]%mod)%mod;
		}
	//	cout<<'\n';
		cout<<sum<<'\n';
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
