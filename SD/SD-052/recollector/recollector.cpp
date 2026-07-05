#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll M=998244353;
int read(){
	int x=0;
	char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) x=x*10+(c-'0'),c=getchar();
	return x;
}
ll qpow(ll a,ll b){
	ll sum=1;
	while(b){
		if(b&1) sum=sum*a%M;
		a=a*a%M,b>>=1;
	}
	return sum;
}
ll inv[5005];
int c,t,n,x,y,a[5005],b[5005];
vector<int> v[5005];
int siz[5005];
void dfs1(int x,int fa){
	siz[x]=1;
	for(int i=0;i<v[x].size();i++){
		if(v[x][i]==fa) continue;
		dfs1(v[x][i],x),siz[x]+=siz[v[x][i]];
	}
	for(int i=0;i<v[x].size()-1;i++){
		if(v[x][i]==fa) swap(v[x][i],v[x][v[x].size()-1]);
	}
}
ll sum,cnt,p;
int check(int x,int fa){
	int k=0,m=0;
	for(int i=0;i<v[x].size();i++){
		if(v[x][i]==fa) continue;
		int y=check(v[x][i],x);
		if(i!=b[x]) cnt=(cnt+siz[v[x][i]])%M;
		else k=y;
		m+=y;
	}
	if(k) p=p*k%M*inv[m]%M;
	return k+1;
}
void dfs2(int k){
	if(k==n+1){
		p=1,cnt=0,check(1,0),sum=(sum+cnt*p%M)%M;
		return;
	}
	if(a[k]==0) dfs2(k+1);
	for(int i=0;i<a[k];i++){
		b[k]=i;
		dfs2(k+1);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),t=read();
	for(int i=1;i<=5000;i++) inv[i]=qpow(i,M-2);
	while(t--){
		n=read();
		for(int i=1;i<=n;i++) v[i].clear(),siz[i]=0;
		for(int i=1;i<n;i++){
			x=read(),y=read();
			v[x].push_back(y),v[y].push_back(x);
		}
		for(int i=1;i<=n;i++) a[i]=v[i].size()-1;a[1]++;
		sum=0;
		dfs1(1,0);
		dfs2(1);
		printf("%lld\n",sum);
	}	
	return 0;
}
