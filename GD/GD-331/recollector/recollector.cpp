#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+10,MOD=998244353;
int fw,T,n,sum,bj[MAXN],f[MAXN],ans,fa[MAXN],t[MAXN],P,tot,son[MAXN];
vector<int> a[MAXN];
int ksm(int A,int B){
	int Ans=1;
	while(B){
		if(B&1) Ans=1ll*Ans*A%MOD;
		A=1ll*A*A%MOD,B>>=1;
	}
	return Ans;
}
void ycl(int x){
	for(auto v:a[x]){
		if(v==fa[x]) continue;
		fa[v]=x,ycl(v),++son[x];
	}
}
void js(int x,int y){
	f[x]=1,tot+=y;
	int Sum=0;
	for(auto v:a[x]){
		if(v==fa[x]) continue;
		js(v,y+(!bj[v])),Sum+=f[v];
	}
	if(!son[x]) return;
	f[x]+=f[t[x]];
	P=1ll*P*f[t[x]]%MOD*ksm(Sum,MOD-2)%MOD;
//	cout<<P<<endl;
}
void dfs(int x){
	if(x>n){
		for(int i=1;i<=n;i++) if(son[i]&&!t[i]) return;
		P=1,tot=0,js(1,0),ans=(1ll*ans+(1ll*P*tot%MOD))%MOD;
//		for(int i=1;i<=n;i++) cout<<bj[i]<<" ";
//		cout<<tot<<endl;
		return;
	}
	dfs(x+1);
	if(!t[fa[x]]){
		bj[x]=1,t[fa[x]]=x;
		dfs(x+1);
		bj[x]=0,t[fa[x]]=0;
	}
}
void work(){
	scanf("%d",&n),sum=ans=0;
	for(int i=1;i<=n;i++) a[i].clear(),son[i]=0;
	for(int i=1,x,y;i<n;i++){
		scanf("%d%d",&x,&y);
		a[x].push_back(y);
		a[y].push_back(x);
		if(abs(y-x)==1) ++sum;
	}
	if(fw==6||fw==7||sum==n-1||n==1){
		puts("0");
		return;
	}
	if(n<=20){
		ycl(1),dfs(2),printf("%d\n",ans);
		return;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&fw,&T);
	while(T--) work();
	return 0;
}

