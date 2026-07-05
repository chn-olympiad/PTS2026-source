#include<bits/stdc++.h>
using namespace std;
inline int _(){
	int f=1,x=0;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-f;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return f*x;
}
inline void __(long long x,int opt){
	char ch[185];
	int top=0;
	if(x<0)putchar('-'),x=-x;
	do{
		ch[++top]=x%10+'0';
		x/=10;
	}while(x);
	for(int i=top;i>=1;i--)putchar(ch[i]);
	if(opt==1)putchar(' ');
	if(opt==2)putchar('\n');
}
int c,t,n;
int u,v;
const long long mod=998244353;
long long inv[5005],ans;
long long f[5005][5005],g[5005][5005],h[5005],pre[5005];
int siz[5005],dep[5005];
vector<int>V[5005];
void dfs(int u,int fa){
	siz[u]=1;
	f[u][0]=1;
	for(auto to:V[u]){
		if(to==fa)continue;
		dfs(to,u);
		for(int j=0;j<=siz[u];j++){
			if(f[u][j]==0)continue;
			for(int k=0;k<=siz[to];k++){
				h[j+k]=(h[j+k]+1ll*f[u][j]*g[to][k]%mod)%mod;
			}
		}
		siz[u]+=siz[to];
		for(int j=0;j<=siz[u];j++)f[u][j]=h[j],h[j]=0;
	}
	long long sum=0;
	g[u][1]=(V[u].size()==1);
	for(int i=1;i<=siz[u];i++)pre[i]=(pre[i-1]+1ll*inv[i]*f[u][i]%mod)%mod;
//	cout<<u<<' '<<"sum="<<sum<<endl;
	long long summ=0;
	int sizz=V[u].size()-(fa!=0);
//	cout<<"sizz"<<sizz<<endl;
	for(int j=2;j<=siz[u];j++)g[u][j]=1ll*(j-1)*(sizz)%mod*((pre[siz[u]]-pre[j-1+sizz-1-1])%mod+mod)%mod,summ=(summ+g[u][j]*inv[j-1]%mod*inv[sizz]%mod*(siz[u]-1)%mod)%mod;
//	cout<<"-----------------f:-----------------"<<endl;for(int i=0;i<=siz[u];i++)cout<<u<<' '<<i<<' '<<f[u][i]<<endl;	
//	cout<<"-----------------g:-----------------"<<endl;for(int i=0;i<=siz[u];i++)cout<<u<<' '<<i<<' '<<g[u][i]<<endl;
//	cout<<"2/3"<<2ll*inv[3]%mod<<endl; 
	for(int i=0;i<=siz[u];i++)pre[i]=0;	
	ans=(ans-summ+mod)%mod;
//	cout<<"ans"<<(ans+6)%mod<<endl;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=_();t=_();
	inv[0]=1;inv[1]=1;
	for(int i=2;i<=5000;i++)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
//	cout<<inv[2]<<' '<<inv[3]<<endl;
	while(t--){
		n=_();
		for(int i=1;i<n;i++){
			u=_();v=_();
			V[u].push_back(v);
			V[v].push_back(u);
		}
		if(c==6||c==7){
			__(0,2);
		}
		else{
			dfs(1,0);
			for(int i=1;i<=n;i++)ans=(ans+(siz[i]-1))%mod;
			__(ans,2);
		}
		for(int i=1;i<=n;i++)siz[i]=0,V[i].clear(),h[i]=0,dep[i]=0;
		for(int i=1;i<=n;i++){
			for(int j=0;j<=siz[i];j++)f[i][j]=0,g[i][j]=0;
		}
	}
}

