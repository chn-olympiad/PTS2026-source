#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=201010;
ll c,n,m,tot,head[N],vis[N],pos,ans[4],f[N][27];
struct tt{ll to,next;}e[N];
struct node{int siz,id,dep;}a[N];
void add(ll u,ll v){
	e[++tot].to=v;
	e[tot].next=head[u];
	head[u]=tot;
}
void dfs(ll u,ll fa){
	a[u].dep=a[fa].dep+1,f[u][0]=fa;
	for(int i=1;i<=25;i++)f[u][i]=f[f[u][i-1]][i-1];
	for(int i=head[u];i;i=e[i].next){
		ll v=e[i].to;
		if(v==fa)continue;
		dfs(v,u);
		a[u].siz+=a[v].siz;
	}
}
ll lca(ll x,ll y){
	if(a[x].dep<a[y].dep)swap(x,y);
	for(int i=25;i>=0;i--)if(a[f[x][i]].dep>=a[y].dep)x=f[x][i];
	if(x==y)return x;
	for(int i=25;i>=0;i--)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
	return f[x][0];
}
bool cmp(node a,node b){return a.siz>b.siz;}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ll u,v;
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		vis[u]++,vis[v]++;
		add(u,v);
		add(v,u);
	}
	if(vis[u]==n-1)pos=u;
	if(vis[v]==n-1)pos=v;
	cin>>m;
	dfs(1,0);
	while(m--){
		ll s,t,os,ot,r;
		cin>>s>>t>>os>>ot>>r;
		if(r==1){
			ll res=0;
			if(!os&&!ot)if(s==t)res++;
			if(os^ot)res++;
			if(os&&ot)res+=a[s].dep+a[t].dep-2*a[lca(s,t)].dep+1;
			cout<<res<<"\n";
		}
		else if(pos){
			ans[1]=ans[2]=ans[3]=0;
			if(!ot&&!os){
				if(s==t)ans[1]++;
				else{
					if(s==pos||(s!=pos&&t==pos))ans[2]++;
					if(s!=pos&&t!=pos)ans[3]++;
				}
			}
			if(ot&&os){
				if(s==t)ans[1]++;
				else{
					if(s!=pos&&t!=pos)ans[1]+=3,ans[2]+=4,ans[3]+=2;
					else ans[1]+=2,ans[2]+=2; 
				}
			}
			if(os^ot){
				if(s==t)ans[1]++;
				else{
					if(s!=pos&&t!=pos)ans[1]++,ans[2]++,ans[3]++;
					else ans[1]++,ans[2]++;
				}
			}
			ll res=0;
			for(int i=1;i<=min(r,3ll);i++)res+=ans[i];
			cout<<res<<"\n";
		}
		else if(os==ot&&os==0){
			ll num=0;
			for(int i=1;i<=n;i++)a[i].siz=1,a[i].id=i;
			dfs(s,0);
			sort(a+1,a+n+1,cmp);
			for(int i=1;i<=n;i++){
				if(a[i].siz!=a[i-1].siz)num++;
				if(a[i].id==t)break;
			}
			if(num<=r)cout<<"1\n";
			else cout<<"0\n";
		}
	}
	return 0;
}
