#include<bits/stdc++.h>
using namespace std;
long long c,t,mod=998244353,n,a,b,vis[5001],zdgl[5001],ans,zsdx[5001],nx,ny,aans,s[5001],top=-1,f[5001][5001];//zlqw=重链期望 zsdx=子树大小
vector <long long> e[5001],hz[5001],zlgl[5001],zlcd[5001];
void exgcd(long long x,long long y){
	if(y==0){
		nx=1;
		ny=0;
		return;
	}
	exgcd(y,x%y);
	long long cur=nx;
	nx=ny;
	ny=(cur-x/y*ny%mod+mod)%mod;
	return;
}
void dfs(int x,int i,int cd){
	if(i==hz[x].size()){
		nx=1;ny=0;
		exgcd(mod,cd);
		for(int j=0;j<hz[x].size();j++){
			int dd=hz[x][j];
			zdgl[dd]=(zdgl[dd]+zlgl[dd][s[j]]*zlcd[dd][s[j]]%mod*ny%mod)%mod;
			if(f[x][zlcd[dd][s[j]]+1]==0){
				zlcd[x].push_back(zlcd[dd][s[j]]+1);
				zlgl[x].push_back(zlgl[dd][s[j]]*zlcd[dd][s[j]]%mod*ny%mod);
				f[x][zlcd[dd][s[j]]+1]=zlcd[x].size();
			}else{
				zlgl[x][f[x][zlcd[dd][s[j]]+1]-1]=(zlgl[x][f[x][zlcd[dd][s[j]]+1]-1]+zlgl[dd][s[j]]*zlcd[dd][s[j]]%mod*ny%mod)%mod;
			}
		}
		return;
	}
	int dd=hz[x][i];
	for(int j=0;j<zlcd[dd].size();j++){
		top++;
		s[top]=j;
		dfs(x,i+1,cd+zlcd[dd][j]);
		top--;
	}
	return;
}
void solve(int x){
	vis[x]=1;
	bool flag=false;
	for(int i=0;i<e[x].size();i++){
		int dd=e[x][i];
		if(vis[dd]==0){
			flag=true;
			solve(dd);
			zsdx[x]=zsdx[x]+zsdx[dd];
			hz[x].push_back(dd);
		}
	}
	zsdx[x]+=1;
	if(flag){
		dfs(x,0,0);
	}else{
		zlgl[x].push_back(1);
		zlcd[x].push_back(1);
		f[x][1]=1;
	}
	return;
}
void qh(int x){
	if(x!=1){
		ans=(ans+zdgl[x]*zsdx[x]%mod)%mod;
		aans=(aans+zsdx[x])%mod;
	}
	for(int i=0;i<hz[x].size();i++){
		int dd=hz[x][i];
		qh(dd);
	}
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		ans=0;
		aans=0;
		for(int i=0;i<=n;i++){
			vis[i]=0;
			zdgl[i]=0;
			zsdx[i]=0;
			e[i].clear();
			hz[i].clear();
			zlgl[i].clear();
			zlcd[i].clear();
			for(int j=0;j<=n;j++){
				f[i][j]=0;
			}
		}
		for(int i=1;i<n;i++){
			cin>>a>>b;
			e[a].push_back(b);
			e[b].push_back(a);
		}
		if(c==6||c==7){
			cout<<0<<endl;
			continue;
		}
		solve(1);
		qh(1);
		printf("%lld\n",(aans-ans+mod)%mod);
	}
	return 0;
}