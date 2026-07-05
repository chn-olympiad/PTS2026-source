#include<bits/stdc++.h>
#define p 998244353
#define int long long
using namespace std;
int id,t,n,ni[5005],dp[5005][5005],tp[5005][5005],hp[5005][5005],vis[5005],sh[5005],s[5005],fa[5005],g[5005],tot,now[5005],wc[5005],ans[5005],he[5005];
vector<int> a[5005];
int q(int x,int y){
	int u=1,v=x;
	while(y!=0){
		if(y%2==1){
			u*=v;
			u%=p;
		}
		v*=v;
		v%=p;
		y>>=1;
	}
	return u;
}
void dfs1(int x){
	//dp:i zi shu nei,sh du wei j de gai lu
	//tp:qian i ge,sheng du he wei j de gai lu
	//hp:hou i ge....
	if(a[x].size()==1&&x!=1){
		dp[x][1]=1;
		return;
	}
	for(int i=0;i<=sh[x];i++){
		dp[x][i]=0;
	}
	for(int i:a[x]){
		if(i==fa[x]){
			continue;
		}
		dfs1(i);
	}
	tot=0;
	for(int i:a[x]){
		if(i==fa[x]){
			continue;
		}
		tot++;
		now[tot]=i;
		wc[tot]=wc[tot-1]+sh[i];
	}
	tp[0][0]=1;
	for(int o=1;o<=tot;o++){
		int i=now[o];
		for(int j=0;j<=wc[o-1]+sh[i];j++){
			tp[o][j]=0;
		}
		for(int j=0;j<=wc[o-1];j++){
			for(int k=0;k<=sh[i];k++){
				tp[o][j+k]+=tp[o-1][j]*dp[i][k];
				tp[o][j+k]%=p;
			}
		}
	}
	hp[tot+1][0]=1;
	for(int o=tot;o>=1;o--){
		int i=now[o];
		for(int j=0;j<=wc[tot]-wc[o]+sh[i];j++){
			hp[o][j]=0;
		}
		for(int j=0;j<=wc[tot]-wc[o];j++){
			for(int k=0;k<=sh[i];k++){
				hp[o][j+k]+=hp[o+1][j]*dp[i][k];
				hp[o][j+k]%=p;
			}
		}
	}
	for(int o=1;o<=tot;o++){
		int i=now[o];
		for(int j=0;j<=wc[tot]-wc[o]+wc[o-1];j++){
			g[j]=0;
		}
		for(int j=0;j<=wc[o-1];j++){
			for(int k=0;k<=wc[tot]-wc[o];k++){
				g[j+k]+=tp[o-1][j]*hp[o+1][k];
				g[j+k]%=p;
			}
		}
		for(int j=1;j<=sh[i];j++){
			for(int k=1;k<=wc[tot]-wc[o]+wc[o-1];k++){
				int u=k*ni[j+k];
				u%=p;
				u*=dp[i][j];
				u%=p;
				u*=g[k];
				u%=p;
				ans[i]+=u;
				ans[i]%=p;
			}
		}
		for(int j=1;j<=sh[i];j++){
			for(int k=0;k<=wc[tot]-wc[o]+wc[o-1];k++){
				int u=j*ni[j+k];
				u%=p;
				u*=dp[i][j];
				u%=p;
				u*=g[k];
				u%=p;
				dp[x][j+1]+=u;
				dp[x][j+1]%=p;
			}
		}
	}
}
void dfs(int x){
	vis[x]=1;
	s[x]=0;
	sh[x]=1;
	he[x]=1;
	for(int i:a[x]){
		if(vis[i]==1){
			continue;
		}
		fa[i]=x;
		dfs(i);
		sh[x]=max(sh[x],sh[i]+1);
		s[x]+=sh[i];
		he[x]+=he[i];
	}
}
void sol(){
	cin>>n;
	ni[0]=1;
	for(int i=1;i<=n;i++){
		vis[i]=0;
		fa[i]=0;
		a[i].clear();
		ans[i]=0;
		ni[i]=q(i,p-2);
	}
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		a[x].push_back(y);
		a[y].push_back(x);
	}
	dfs(1);
	dfs1(1);
	int u=0;
	for(int i=1;i<=n;i++){
		u+=ans[i]*he[i];
		u%=p;
	}
	cout<<u<<endl;	
}
signed main(){
	cin.tie(0);
	cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>id>>t;
	for(int i=1;i<=t;i++){
		sol();
	}
}
