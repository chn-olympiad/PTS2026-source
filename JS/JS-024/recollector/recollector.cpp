#include<bits/stdc++.h>
using namespace std;
int f[5005],g[5005],ans,siz[5005],len[5005],dp[5005][5005],invs[5005];
vector<int> son[5005];
int n;
const int mod=998244353;
inline int ksm(int p,int q=mod-2){
	int base=1;
	while(q){
		if(q&1) base=base*1ll*p%mod;
		q>>=1;
		p=p*1ll*p%mod;
	}
	return base;
}
inline void dfs(int p,int q){
	siz[p]=len[p]=1;
	int sum=0;
	if(q!=-1 && son[p].size()==1){
		dp[p][1]=1;
		return;
	}
	for(int i:son[p]){
		if(i==q) continue;
		dfs(i,p);
	}
	memset(f,0,sizeof(f));
	memset(g,0,sizeof(g));
	f[0]=1;
	for(int i:son[p]){
		if(i==q) continue;
		siz[p]+=siz[i],len[p]=max(len[p],len[i]+1);
		sum+=len[i];
		for(int j=sum-len[i];j>=0;j--){
			if(!f[j]) continue;
			for(int k=1;k<=len[i];k++){
				if(!dp[i][k]) continue;
				f[j+k]=(f[j+k]+dp[i][k]*1ll*f[j]%mod)%mod;
			}
			f[j]=0;
		}
	}
	
//	cout<<p<<" &&&& "<<f[4]<<" "<<f[5]<<"%\n";
	int minn=0;
	for(int i:son[p]){
		if(i==q) continue;
		minn=len[i];
		for(int j=1;j<=len[i];j++){
			if(dp[i][j]){
				minn=j;
				break;
			}
		}
		int inv=ksm(dp[i][minn]);
		for(int j=0;j<=sum-len[i]+minn;j++) g[j]=f[j];
		for(int j=0;j<=sum-len[i];j++){
			if(g[j+minn]){
				g[j]=g[j+minn]*1ll*inv%mod;
			}
			if(!g[j]) continue;
			for(int k=1;k<=len[i] && k+j<=sum-len[i]+minn;k++){
				if(!dp[i][k]) continue;
				g[j+k]=(g[j+k]+mod-dp[i][k]*1ll*g[j]%mod)%mod;
			}
		}
//		cout<<i<<" == ";
//		for(int k=0;k<=sum-len[i];k++) cout<<g[k]<<" ";
//		cout<<"**\n";
		for(int j=1;j<=len[i];j++){
			for(int k=0;k<=sum-len[i];k++){
				dp[p][j+1]=(dp[p][j+1]+g[k]*1ll*dp[i][j]%mod*j%mod*invs[k+j]%mod)%mod;
				ans=(ans+(mod-siz[i])*1ll*g[k]%mod*dp[i][j]%mod*j%mod*invs[k+j]%mod)%mod;
			}
		}
	}
	ans=(ans+siz[p]-1)%mod;
//	cout<<p<<" | "<<len[p]<<" | ";
//	for(int i=1;i<=len[p];i++) cout<<dp[p][i]*10ll%mod<<' ';
//	cout<<"\n";
}
int c,t;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=5000;i++) invs[i]=ksm(i);
	scanf("%d %d",&c,&t);
	while(t--){
		cin>>n;
		int p,q;
		for(int i=1;i<=n;i++) son[i].clear();
		ans=0;
		memset(dp,0,sizeof(dp));
		memset(siz,0,sizeof(siz));
		memset(len,0,sizeof(len));
		for(int i=1;i<n;i++){
			scanf("%d %d",&p,&q);
			son[p].push_back(q),son[q].push_back(p);
		}
		dfs(1,-1);
		cout<<ans<<"\n";
	}
	return 0;
}


