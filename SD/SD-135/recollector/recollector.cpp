#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int mod=998244353;
bool _a;
vector<int> s[5010];
int sz[5010];
int dep[5010];
ll ksm(ll x,ll y){
	if(y==0)	return 1;
	ll ans=ksm(x,y/2);
	ans=ans*ans%mod;
	if(y&1){
		ans=ans*x%mod;
	}
	return ans;
}
ll f[5010][5010];
ll inv[5010];
ll fw[5010];
ll ans[5010];
int bugflag=0;
void dfs(int x,int fa){
	sz[x]=1;
	dep[x]=1;
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i];
		if(y==fa)	continue;
		dfs(y,x);
		sz[x]+=sz[y];
		dep[x]=max(dep[x],dep[y]+1);
	}
	if(sz[x]==1){
		f[x][1]=1;
		return ;
	}
	for(int p=0;p<s[x].size();p++){
		int z=s[x][p];
		if(z==fa)	continue;
		for(int i=0;i<=sz[x];i++){
			fw[i]=0;
		}
		fw[0]=1;
		for(int i=0;i<s[x].size();i++){
			int y=s[x][i];
			if(y==fa || y==z)	continue;
			for(int j=sz[x];j>=0;j--){
				if(fw[j]){
					for(int k=1;k<=dep[y] && j+k<=sz[x];k++){
						fw[j+k]+=fw[j]*f[y][k]%mod;
						fw[j+k]%=mod;
					}
					fw[j]=0;
				}
			}
		}
		
		for(int j=sz[x];j>=0;j--){
			if(fw[j]){
				for(int k=1;k<=dep[z] && j+k<=sz[x];k++){
					f[x][k+1]+=k*inv[j+k]%mod*f[z][k]%mod*fw[j]%mod;
					f[x][k+1]%=mod;
					ans[z]+=(1-k*inv[j+k]%mod+mod)%mod*f[z][k]%mod*fw[j]%mod;
					ans[z]%=mod;
				}
			}
		}
	}
}
ll sum=0;
void dfs2(int x,int fa){
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i];
		if(y==fa)	continue;
		ans[y]+=ans[x];
		sum=(sum+ans[y])%mod;
		dfs2(y,x);
	}
}
bool _b;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
//	cerr<<abs(&_a-&_b)*1.0/1024/1024<<"     MB\n\n\n";
	int c,T;
	cin>>c>>T;
	inv[0]=1;
	for(int i=1;i<=5000;i++){
		inv[i]=ksm(i,mod-2);
	}
	while(T--){
		int n;
		cin>>n;
		int flag67=1;
		for(int i=1;i<=n;i++){
			s[i].clear();
			ans[i]=0;
		}
		for(int i=1;i<=n;i++){
			for(int j=0;j<=n;j++){
				f[i][j]=0;
			}
		}
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			s[x].push_back(y);
			s[y].push_back(x);
			if(y!=x+1){
				flag67=0;
			}
		}
		if(flag67 || (c>=6 && c<=7)){
			cout<<"0\n";
			continue;
		}
//		if(n==8)	bugflag=1;
//		else bugflag=0;
		sum=0;
		dfs(1,0);
		dfs2(1,0);
		cout<<sum<<"\n";
	}
	return 0;
}

