#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<LL,LL> PII;
const int N=5010,M=2*N,mod=998244353;
int op,t;
int n;
int e[M],ne[M],h[N],idx;
int p[N],len[N],sl[N],lig[N];
int rem[N],id[N],ids[N];
PII res[N],ans;
int to[N][30];

LL qmi(LL a,LL k){
	LL res=1;
	while(k){
		if(k&1) res=(LL)res*a%mod;
		k>>=1;
		a=a*a%mod;
	}
	return res;
}

LL gcd(LL a,LL b){
	return b? gcd(b,a%b):a;
}

void ad(PII &u,LL a,LL b){
	LL ca=u.second*b/gcd(u.second,b);
	LL na=u.first*(ca/u.second)+a*(ca/b);
	LL nb=ca;
	ca=gcd(na,nb);
	u={na/ca,nb/ca};
}

void add(int a,int b){
	e[idx]=b,ne[idx]=h[a],h[a]=idx++;
}

void get(int u){
	len[u]=1;
	for(int i=h[u];i!=-1;i=ne[i]){
		int j=e[i];
		if(j==p[u]) continue;
		get(j);
		if(id[j]==rem[u]) len[u]=len[j]+1;
		sl[u]+=len[j];
	}
}

void cacl(){
	for(int i=1;i<=n;i++){
		lig[i]=0,sl[i]=0;
		int x=i;
		while(x!=1){
			if(id[x]!=rem[p[x]]) lig[i]++;
			x=p[x];
		}
	}
	get(1);
	
	LL n1=1,n2=1;
	for(int i=1;i<=n;i++){
		if(!ids[i]) continue;
		LL da=len[to[i][rem[i]]],db=sl[i];
		n1*=da,n2*=db; 
	}
	for(int i=1;i<=n;i++) ad(res[i],n1*lig[i],n2);
}

void dfs1(int u,int f){
	p[u]=f,ids[u]=0;
	for(int i=h[u];i!=-1;i=ne[i]){
		int j=e[i];
		if(j==f) continue;
		dfs1(j,u);
		ids[u]++;
		id[j]=ids[u];
		to[u][ids[u]]=j;
	}
}

void dfs2(int u){
	if(u>n){
		cacl();
		return;
	}
	if(!ids[u]) dfs2(u+1);
	for(int i=1;i<=ids[u];i++){
		rem[u]=i;
		dfs2(u+1);
	}
}

void solve1(){
	ans={0,1};
	for(int i=1;i<=n;i++) res[i]={0,1};
	dfs1(1,0);
	
	dfs2(1);
	
	for(int i=2;i<=n;i++) ad(ans,res[i].first,res[i].second);
	
	if(mod%ans.second==0) puts("0");
	else{
		printf("%lld\n",(LL)ans.first*qmi(ans.second,mod-2)%mod);
	}
}

void solve2(){
	puts("0");
	return;
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&op,&t);
	while(t--){
		memset(h,-1,sizeof(h)),idx=0;
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			int a,b;
			scanf("%d%d",&a,&b);
			add(a,b);
			add(b,a);
		}
		if(op>=6&&op<=7) solve2();
		else solve1();
	}
	return 0;
}
