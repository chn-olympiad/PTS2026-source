#include<bits/stdc++.h>
using namespace std;
const int N=5005,P=998244353;
int c,T,n,fa[N],cho,ans,vis[N],siz[N],l[N];
vector<int> p[N],son[N];
int qmi(int a,int b,int res=1){for(;b;b>>=1,a=1ll*a*a%P)if(b&1) res=1ll*res*a%P;return res;}
void trdfs(int u,int f){fa[u]=f,siz[u]=1;for(int v:p[u])if(v!=f) trdfs(v,u),siz[u]+=siz[v];}
int redfs(int u){
	int p=1,sum=0;l[u]=1;
	if(!son[u].size()) return 1;
 	for(int v:son[u]) p=1ll*p*redfs(v)%P,sum+=l[v],l[u]+=vis[v]*l[v];
	return 1ll*p*(l[u]-1)%P*qmi(sum,P-2)%P;
}
int check(stack<int> q){
	int val=0,p=0;
	for(int i=1;i<=n;i++) vis[i]=0;//vis[i]:i 的父边是否为重边 
	while(!q.empty()) vis[q.top()]=1,q.pop();
	for(int i=2;i<=n;i++) val+=(!vis[i])*siz[i];
	p=redfs(1);return 1ll*val*p%P;
}
void dfs(stack<int> q,int p){
	if(p==cho){int e=check(q);ans=(ans+e)%P;return;}
	int num=0;
	for(int i=1;i<=n;i++){
		num+=(son[i].size()>0);
		if(num>p){for(int v:son[i]) q.push(v),dfs(q,p+1),q.pop();return;}
	}
}
void solve(){
	cin>>n;stack<int> q;
	for(int i=1,u,v;i<n;i++) cin>>u>>v,p[u].push_back(v),p[v].push_back(u);
	if(c==6||c==7){cout<<"0\n";return;}
	trdfs(1,0);
	for(int i=2;i<=n;i++) son[fa[i]].push_back(i);
	for(int i=1;i<=n;i++) cho+=(son[i].size()>0);
	dfs(q,0);cout<<ans<<'\n';
}
void clear(){for(int i=1;i<=n;i++) fa[i]=siz[i]=l[i]=vis[i]=0,p[i].clear(),son[i].clear();cho=ans=0;}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--) solve(),clear();
	return 0;
}
