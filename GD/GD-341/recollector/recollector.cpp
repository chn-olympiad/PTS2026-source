#include<bits/stdc++.h>
#define int long long
using namespace std;
long long const mod=998244353;
int powk(int num,int k){
	int d=1;
	while(k){
		if(k%2==1){
			d*=num;
			d%=mod;
		}
		k/=2;
		num*=num;
		num%=mod;
	}
	return d;
}
int f[5005][5005];
int head[5005],tot;
struct edge{
	int to,nxt,w;
}a[10005];
void add(int u,int v){
	a[++tot].nxt=head[u];
	a[tot].to=v;
	head[u]=tot;
}
long long n;
int tmp[5005][5005];
void dfs(int x,int fa){
	bool flag=0;
	for(int i=head[x];i;i=a[i].nxt){
		int v=a[i].to;
		if(v==fa)continue;
		dfs(v,x);
		flag=1;
		
	}
	if(!flag){
		f[x][1]=1;
		return;
	}
	for(int i=head[x];i;i=a[i].nxt){
		int v=a[i].to;
		if(v==fa)continue;
		int cn=0;
		tmp[0][0]=1;
		for(int j=head[x];j;j=a[j].nxt){
			int v1=a[j].to;
			if(v1==fa||v1==v)continue;
			++cn;
			for(int k=1;k<=n;++k){
				for(int k2=k-1;k2>=0;--k2){
					tmp[cn][k]+=tmp[cn-1][k2]*f[v1][k-k2]%mod;
					tmp[cn][k]%=mod;
				}
			}
		}
		for(int j=cn;j<n;++j){
			for(int k=1;k<=n-j;++k){
				a[i].w+=tmp[cn][j]*f[v][k]%mod*k%mod*powk(j+k,mod-2)%mod;
				a[i].w%=mod;
			}
		}
		//cout<<x<<endl;
		//for(int i=0;i<=n;++i)cout<<tmp[cn][i]<<" ";
		//cout<<endl;
		for(int j=0;j<=n;++j){
			f[x][j+1]+=f[v][j]*a[i].w%mod,f[x][j+1]%=mod;
		}
		for(int j=0;j<=cn;++j){
			for(int k=0;k<=n;++k)tmp[j][k]=0;
		}
		//cout<<x<<" "<<a[i].to<<" "<<a[i].w<<endl;
	}
}
int ans[5005][5005];
long long zans=0;
void find(int x,int fa){
	for(int i=head[x];i;i=a[i].nxt){
		int v=a[i].to;
		if(v==fa)continue;
		for(int j=0;j<=n;++j){
			ans[v][j]=ans[x][j]*a[i].w%mod;
			ans[v][j]%=mod;
			if(j){
				ans[v][j]+=ans[x][j-1]*(mod+1-a[i].w)%mod;
				ans[v][j]%=mod;
			}
			zans+=ans[v][j]*j%mod;
			zans%=mod;
			//cout<<ans[x][j]<<endl;
		}
		find(v,x);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	long long c,t;
	cin>>c>>t;
	while(t--){
		cin>>n;
		tot=0;
		for(int i=0;i<=n;++i){
			for(int j=0;j<=n;++j)f[i][j]=0;
			head[i]=0;
		}
		memset(f,0,sizeof(f));
		for(int i=0;i<=2*n;++i)a[i].nxt=a[i].to=a[i].w=0;
		for(int i=1;i<n;++i){
			long long u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		dfs(1,0);
		memset(ans,0,sizeof(ans));
		ans[1][0]=1;
		zans=0;
		//cout<<"ddd"<<f[2][2]<<endl;
		find(1,0);
		cout<<zans<<endl;
	}	
	return 0;
}

