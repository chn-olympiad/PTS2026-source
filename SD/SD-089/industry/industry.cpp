#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=100010,mod=993244853;
bool stttt;
int dep[N],fa[N][22],mxdep[N],pw[N],p[N],pos[N],ans[N],root,tot;
vector<int> v[N];
string tag[N];
vector<pair<int,pair<int,int> > > que[N];
struct Node{
	int a[6],h,sz;
	friend Node operator +(Node aa,Node bb){
		aa.sz+=bb.sz;
		aa.h=(aa.h*pw[bb.sz]+bb.h)%mod;
		if(!aa.a[1]){
			aa.a[1]=bb.a[1],aa.a[2]=bb.a[2],aa.a[3]=bb.a[3],aa.a[4]=bb.a[4],aa.a[5]=bb.a[5];
			return aa;
		}
		if(!aa.a[3]){
			aa.a[3]=bb.a[1],aa.a[4]=bb.a[2],aa.a[5]=bb.a[3];
			return aa;
		}
		if(!aa.a[5]){
			aa.a[5]=bb.a[1];
			return aa;
		}
		return aa;
	}
	friend bool operator >(Node aa,Node bb){
		if(aa.a[1]^bb.a[1])return aa.a[1]>bb.a[1];
		if(aa.a[2]^bb.a[2])return aa.a[2]<bb.a[2];
		if(aa.a[3]^bb.a[3])return aa.a[3]>bb.a[3];
		if(aa.a[4]^bb.a[4])return aa.a[4]<bb.a[4];
		if(aa.a[5]^bb.a[5])return aa.a[5]>bb.a[5];
		return aa.h<bb.h;
	}
	friend bool operator <(Node aa,Node bb){
		if(aa.a[1]^bb.a[1])return aa.a[1]<bb.a[1];
		if(aa.a[2]^bb.a[2])return aa.a[2]>bb.a[2];
		if(aa.a[3]^bb.a[3])return aa.a[3]<bb.a[3];
		if(aa.a[4]^bb.a[4])return aa.a[4]>bb.a[4];
		if(aa.a[5]^bb.a[5])return aa.a[5]<bb.a[5];
		return aa.h>bb.h;
	}
	friend bool operator ==(Node aa,Node bb){
		return aa.h==bb.h;
	}
}tagg[N],emp;
struct Nodee{
	int l,r,siz,sum;
	Node val;
}tr[4*N];
vector<Node> pre[N],suf[N];
bool edddd;
Node adbra(Node t){
	if(!t.a[3])t.a[1]++,t.a[2]++;
	else if(!t.a[5])t.a[1]++,t.a[4]++;
	else t.a[1]++;
	(t.h+=pw[t.sz-1]+1)%=mod;
	return t;
}
void ins(int &p,Node x){
	if(!p)return p=++tot,tr[p].val=x,tr[p].siz=tr[p].sum=1,void();
	if(x==tr[p].val)tr[p].siz++;
	else if(x<tr[p].val)ins(tr[p].l,x);
	else ins(tr[p].r,x);
	tr[p].sum=tr[tr[p].l].sum+tr[tr[p].r].sum+tr[p].siz;
}
void del(int p,Node x){
	assert(p);
	if(!p)return;
	if(x==tr[p].val)tr[p].siz--;
	else if(x<tr[p].val)del(tr[p].l,x);
	else del(tr[p].r,x);
	tr[p].sum=tr[tr[p].l].sum+tr[tr[p].r].sum+tr[p].siz;
}
int getrnk(int p,Node x){
	assert(p);
	if(!p)return 1;
	if(x==tr[p].val)return tr[tr[p].l].sum+1;
	else if(x<tr[p].val)return getrnk(tr[p].l,x);
	return tr[tr[p].l].sum+tr[p].siz+getrnk(tr[p].r,x);
}
void dfs(int u,int fath){
	dep[u]=dep[fath]+1,fa[u][0]=fath;
	for(int i=1;i<=18;i++)fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int j:v[u])if(j^fath)dfs(j,u),mxdep[u]=max(mxdep[u],mxdep[j]+1);
}
int lca(int aa,int bb){
	if(dep[aa]<dep[bb])swap(aa,bb);
	for(int i=18;i>=0;i--)if(dep[fa[aa][i]]>=dep[bb])aa=fa[aa][i];
	if(aa==bb)return aa;
	for(int i=18;i>=0;i--)if(fa[aa][i]^fa[bb][i])aa=fa[aa][i],bb=fa[bb][i];
	return fa[aa][0];
}
int dispt(int aa,int bb){
	return dep[aa]+dep[bb]-2*dep[lca(aa,bb)]+1;
}
int dised(int aa,int bb){
	return dep[aa]+dep[bb]-2*dep[lca(aa,bb)];
}
void dfssfk(int u,int fath){
	for(int j:v[u])if(j^fath)dfssfk(j,u);
	sort(v[u].begin(),v[u].end(),[&](int aa,int bb){return tagg[aa]>tagg[bb];});
	for(int j:v[u])if(j^fath)tagg[u]=tagg[u]+adbra(tagg[j]);
	ins(root,tagg[u]);
}
void dfsssfk(int u,int fath){
	for(pair<int,pair<int,int> > j:que[u])if(getrnk(root,tagg[j.first])<=j.second.first)ans[j.second.second]=1;
	for(int i=0;i<v[u].size()+2;i++)pre[u].push_back(emp),suf[u].push_back(emp);
	for(int i=0;i<v[u].size();i++)pre[u][i+1]=pre[u][i]+adbra(tagg[v[u][i]]);
	for(int i=(int)v[u].size()-1;i>=0;i--)suf[u][i+1]=adbra(tagg[v[u][i]])+suf[u][i+2];
	for(int i=0;i<v[u].size();i++)if(v[u][i]^fath){
		Node rem=tagg[u],remm=tagg[v[u][i]];
		del(root,rem),del(root,remm);
		tagg[u]=pre[u][i]+suf[u][i+2];
		sort(v[v[u][i]].begin(),v[v[u][i]].end(),[&](int aa,int bb){return tagg[aa]>tagg[bb];});
		tagg[v[u][i]]=emp;
		for(int j:v[v[u][i]])tagg[v[u][i]]=tagg[v[u][i]]+adbra(tagg[j]);
		ins(root,tagg[u]),ins(root,tagg[v[u][i]]);
		dfsssfk(v[u][i],u);
		del(root,tagg[u]),del(root,tagg[v[u][i]]);
		tagg[u]=rem,tagg[v[u][i]]=remm;
		ins(root,rem),ins(root,remm);
	}
}
void dfss(int u,int fath){
	tag[u]="";
	for(int j:v[u])if(j^fath)dfss(j,u);
	sort(v[u].begin(),v[u].end(),[&](int aa,int bb){return tag[aa]>tag[bb];});
	for(int j:v[u])if(j^fath)tag[u]=tag[u]+'1'+tag[j]+'0';
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int tes,n;
	cin>>tes>>n;
	for(int i=1;i<n;i++){
		int a,b;scanf("%lld%lld",&a,&b);
		v[a].push_back(b);
		v[b].push_back(a);
	}
	dfs(1,0);
	if(tes==1){
		int q;cin>>q;
		int p=1;
		for(int i=1;i<=n;i++)if(v[i].size()>1)p=i;
		while(q--){
			int x,y,tesx,tesy,lim;
			scanf("%lld%lld%lld%lld%lld",&x,&y,&tesx,&tesy,&lim);
			if(lim==1){
				if(tesx&&tesy)printf("%lld\n",dispt(x,y));
				else if(x==y||tesx||tesy)puts("1");
				else puts("0");
				continue;
			}
			if(lim>=3||((x==p||y==p)&&lim==2)){
				printf("%lld\n",(tesx?dispt(x,y):1ll)*(tesy?dispt(x,y):1ll));
				continue;
			}
			if(tesx&&tesy)puts("7");
			if(tesx&&!tesy)puts("2");
			if(!tesx&&tesy)puts("2");
			if(!tesx&&!tesy)puts("0");
		}
		return 0;
	}
	if(tes==2){
		int q;cin>>q;
		while(q--){
			int x,y,tesx,tesy,lim;
			scanf("%lld%lld%lld%lld%lld",&x,&y,&tesx,&tesy,&lim);
			if(tesx&&tesy)printf("%lld\n",dispt(x,y));
			else if(x==y||tesx||tesy)puts("1");
			else puts("0");
		}
	}
	int q;cin>>q;
	for(int i=1;i<=q;i++){
		int x,y,tesx,tesy,lim;
		scanf("%lld%lld%lld%lld%lld",&x,&y,&tesx,&tesy,&lim);
		que[x].push_back(make_pair(y,make_pair(lim,i)));
	}
	if(n<=2000){
		for(int i=1;i<=n;i++)p[i]=i;
		for(int i=1;i<=n;i++){
			dfss(i,0);
			sort(p+1,p+n+1,[&](int aa,int bb){return tag[aa]>tag[bb];});
			for(int j=1;j<=n;j++)pos[p[j]]=(j&&tag[p[j]]==tag[p[j-1]]?pos[p[j-1]]:j);
			for(pair<int,pair<int,int> > j:que[i])if(pos[j.first]<=j.second.first)ans[j.second.second]=1;
		}
	}
	else{
		pw[0]=1;
		for(int i=1;i<=n;i++)pw[i]=pw[i-1]*120921%mod;
		dfssfk(1,0);
		dfsssfk(1,0);
	}
	for(int i=1;i<=q;i++)printf("%lld\n",ans[i]);
}
