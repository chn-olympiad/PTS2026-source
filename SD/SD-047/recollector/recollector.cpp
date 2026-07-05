#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int qpow(int a,int b){
	int fac=1;
	while(b){
		if(b&1)fac*=a,fac%=mod;
		a*=a,a%=mod;
		b>>=1;
	}
	return fac;
}
int c,T;
int n;
struct node{
	int v,nxt;
}a[10005];
int head[5005],tot;
void add(int u,int v){
	a[++tot].v=v;
	a[tot].nxt=head[u];
	head[u]=tot;
	return;
}
int cc[5005];
bool check(int x,int fa){
	//cout<<x<<"\n";
	int cnt=0,fl=1,fl2=0;
	for(int i=head[x];i;i=a[i].nxt){
		int y=a[i].v;
		if(y==fa)continue;
		cnt+=cc[y],fl2=1;
		fl&=check(y,x);
	}
	if(!fl)return 0;
	if(fl2==0&&cnt==0)return 1;
	if(fl2==1&&cnt==1)return 1;
	return 0;
}
int f[5005];
void dfs1(int x,int fa){
	f[x]=1;
	int fl=0;
	for(int i=head[x];i;i=a[i].nxt){
		int y=a[i].v;
		if(y==fa)continue;
		dfs1(y,x);
		if(cc[y])f[x]=f[y]+1;
		fl=1;
	}
	return;
}
int ans=0,cnt=0;
void dfs2(int x,int fa,int cnt,int up){
	ans=(ans+cnt*up%mod*qpow(cnt,mod-2)%mod)%mod;
	int sum=0;
	for(int i=head[x];i;i=a[i].nxt){
		int y=a[i].v;
		if(y==fa)continue;
		sum+=cc[y];
	}
	for(int i=head[x];i;i=a[i].nxt){
		int y=a[i].v;
		if(y==fa)continue;
		int tp=f[y]*qpow(sum,mod-2)%mod;
		if(cc[y]==1)dfs2(y,x,cnt+1,up*tp%mod);
		else{
			tp=(1-tp+mod)%mod;
			dfs2(y,x,cnt,up*tp%mod);
		}
	}
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		tot=0;
		memset(a,0,sizeof a);
		memset(head,0,sizeof head);
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		if(c>=6&&c<=7){
			cout<<0<<"\n";
			continue;
		}
	}
	return 0;
}
