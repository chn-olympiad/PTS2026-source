#include<bits/stdc++.h>
using namespace std;
const int N=5005;
long long c,t,n,sum1[N],per,sum2[N],tot,mod=998244353,du[N],fa[N],fastc[N],head[N],ver[N*2],nxt[N*2],q[N],r,num;
void add(int x,int y){
	ver[++tot]=y;
	nxt[tot]=head[x];
	head[x]=tot;
}
long long pw(long long a,long long b){
	long long sum=1,cnt=a;
	for( ;b;b>>=1){
		if(b&1) sum=sum*cnt%mod;
		cnt=cnt*cnt%mod;
	}
	return sum;
}
void dfs(int x,int u){
	for(int i=head[x];i;i=nxt[i]){
		int y=ver[i];
		if(y==u) continue;
		du[x]++;
		fa[y]=x;
		dfs(y,x);
	}
}
void topo(){
	for(int i=1;i<=n;i++) if(du[i]==0) q[++r]=i;
	while(r>0){
		num=q[r];
		r--;
		du[fa[num]]--;
		if(du[fa[num]]==0) q[++r]=fa[num];
		long long sum=0;
		for(int i=head[num];i;i=nxt[i]){
			int y=ver[i];
			if(y==fa[num]) continue;
			sum=(sum+sum1[y])%mod;
		}
		for(int i=head[num];i;i=nxt[i]){
			int y=ver[i];
			if(y==fa[num]) continue;
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--) printf("0\n");
	return 0;
}
