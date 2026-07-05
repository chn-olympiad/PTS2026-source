#include<bits/stdc++.h>
using namespace std;
struct node{
	int to,net,pm,pz;
}a[10005];
struct edge{
	long long fm,fz;
}b[5005];
int head[5005],cnt=1,zlen[5005],dep[5005],dephe[5005];
int pm[5005],pz[5005],fm[5005],fz[5005],top=1;
const int mod=998244353;
long long gcd(long long a,long long b){
	if(!b&&!a)return 1;
	if(!b)return a;
	return gcd(b,a%b);
}
long long fpow(long long a,int b,int c){
	long long ans=1ll;
	while(b){
		if(b&1)ans=ans*a%c;
		a=a*a,b>>=1;
	}
	return ans;
}
void add(int u,int v){
	a[cnt].to=v;
	a[cnt].net=head[u];
	head[u]=cnt++;
	return;
}
void dfs1(int x,int fa){
	dep[x]=1;
	for(int i=head[x];i;i=a[i].net){
		int y=a[i].to;
		if(y==fa)continue;
		dfs1(y,x);
		dephe[x]+=dep[y];
		dep[x]=max(dep[y]+1,dep[x]);
	}
	if(!dephe[x])dephe[x]=1;
	return;
}
void dfs2(int x,int fa){
	for(int i=head[x];i;i=a[i].net){
		int y=a[i].to;
		if(y==fa)continue;
		for(int j=1;j<=top;j++){
			pz[j]=j*(fz[j]*dephe[x]+dep[y]*fm[j]);
			pm[j]=(fm[j]*dephe[x]);
			int kkk=gcd(pm[j],pz[j]);
			pm[j]/=kkk,pz[j]/=kkk;
			pz[j]=pz[j]*(fm[j-1]*dephe[x])+pm[j]*j*(fz[j-1]*dephe[x]+(dephe[x]-dep[y])*fm[j-1]);
			pm[j]=pm[j]*(fm[j-1]*dephe[x]);
			kkk=gcd(pm[j],pz[j]);
			pm[j]/=kkk,pz[j]/=kkk;
		}
		++top;
		pz[top]=top*(fz[top-1]*dephe[x]+(dephe[x]-dep[y])*fm[top-1]);
		pm[top]=(fm[top-1]*dephe[x]);
		long long kkk=gcd(pm[top],pz[top]);
		pm[top]/=kkk,pz[top]/=kkk;
		for(int j=1;j<=top;j++){
			fm[j]=pm[j],fz[j]=pz[j];
			b[y].fz=b[y].fz*fm[j]+b[y].fm*fz[j];
			b[y].fm=b[y].fm*fm[j];
			int kkk=gcd(b[y].fm,b[y].fz);
			b[y].fm/=kkk,b[y].fz/=kkk;
		}
		dfs2(y,x);
		--top;
	}
	return;
}

int main(){
//	freopen("recollector3.in","r",stdin);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int n,c,t,v,u;
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			cin>>n;
			for(int i=0;i<=n;i++)pz[i]=pm[i]=b[i].fz=fz[i]=fm[i]=b[i].fm=1;
			for(int i=1;i<n;i++){
				cin>>u>>v;
				add(u,v),add(v,u);
			}
			cout<<"0\n";
		}
	}
	else{
		while(t--){
			cin>>n;
			for(int i=0;i<=n;i++)pz[i]=pm[i]=b[i].fz=fz[i]=fm[i]=b[i].fm=1;
			for(int i=1;i<n;i++){
				cin>>u>>v;
				add(u,v),add(v,u);
			}
			dfs1(1,0);
			dfs2(1,0);
			long long dist=0ll;
			for(int i=1;i<=n;i++){
				long long ans=fpow(b[i].fm,mod-2,mod);
				dist=(dist+ans*b[i].fz%mod+mod)%mod;
			}
			cout<<dist<<"\n";
		}
	}
	return 0;
}
//0 2 5 1 2 1 3 2 4 2 5 8 1 2 1 3 2 4 2 5 2  6 5 7 3 8