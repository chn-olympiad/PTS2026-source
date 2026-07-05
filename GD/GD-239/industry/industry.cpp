#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
const int N=1e5+5;
inline int read(){
	register char ch=getchar();
	register int x(0);
	while(!isdigit(ch))ch=getchar();
	do x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	while(isdigit(ch));
	return x;
}
int dep[N],mx[N],fa[N],n,Q,m,rk[N],ans[N],type,p[N];
struct Query{int y,r,id;};
vector<Query>q[N];
vector<int>e[N],v[N];
bool cmp(int A,int B){
	if(mx[A]!=mx[B])return mx[A]>mx[B];
	if(mx[A]==1)return 0;
	if(mx[A]==2)return e[A].size()-(fa[A]>0)>e[B].size()-(fa[B]>0);
	for(int i=0,j=0;i<(int)e[A].size()&&j<(int)e[B].size();++i,++j){
		if(e[A][i]==fa[A])++i;
		if(e[B][j]==fa[B])++j;
		if(i==(int)e[A].size())return 0;
		if(i<(int)e[A].size()&&j==(int)e[B].size())return 1;
		if(rk[e[A][i]]!=rk[e[B][j]])return rk[e[A][i]]>rk[e[B][j]];
	}
	return e[A].size()-(fa[A]>0)>e[B].size()-(fa[B]>0);
}
void init(int u,int fat,int deep){
	dep[u]=deep;
	mx[u]=1;
	fa[u]=fat;
	for(auto v : e[u]){
		if(v==fa[u])continue;
		init(v,u,deep+1);
		mx[u]=max(mx[u],mx[v]+1);
	}
	v[mx[u]].push_back(u);
}
vector<int>lj(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	vector<int>res;
	while(dep[x]>dep[y]){
		res.push_back(x);
		x=fa[x];
	}
	while(x!=y){
		res.push_back(x),res.push_back(y);
		x=fa[x],y=fa[y];
	}
	res.push_back(x);
	return res;
}
int Query(int x,int y){
	if(x==y)return 1;
	if((int)e[y].size()==n-1||(int)e[x].size()==n-1)return 2;
	return 3;
}
void solve1(){
	for(int i=1;i<=n;++i)
		for(auto x : q[i])
			ans[x.id]+=(Query(i,x.y)<=x.r);
	for(int i=1;i<=Q;++i)
		printf("%d\n",ans[i]);
}
void solve2(){
	for(int i=1;i<=Q;++i)
		printf("%d\n",ans[i]);
}
void dfs(int j,int f){
	int mk=0,tot(0);
	for(auto v : e[j])
		mk=max(mk,mx[v]);
	for(auto v : e[j])
		if(mx[v]==mk)++tot;
	if(tot>1){
		for(int i=1;i<=n;++i){
			if(!v[i].size())break;
			v[i].clear();
		}
		init(j,0,1);
		int idx(0);
		for(int i=1;i<=n;++i){
			if(!v[i].size())break;
			for(auto x : v[i])
				sort(e[x].begin(),e[x].end(),cmp);
			sort(v[i].begin(),v[i].end(),cmp);
			int pre(0);
			for(int k=v[i].size()-1;k>=0;--k){
				if(!pre||cmp(v[i][k],pre))rk[v[i][k]]=++idx;
				else rk[v[i][k]]=idx;
				pre=v[i][k];
			}
		}
		for(int i=1;i<=n;++i)
			p[i]=rk[i];
		sort(p+1,p+1+n);
		for(auto x : q[j]){
			int t=upper_bound(p+1,p+1+n,rk[x.y])-p-1;
			t=n-t+1;
			ans[x.id]+=(t<=x.r);
		}
	}
	else
		for(auto x : q[j])
			if(mx[x.y]>=mk)ans[x.id]++;
	for(auto v : e[j])
		if(v!=f){
			int pm=mx[j],pmv=mx[v];
			mx[j]=mx[v]=1;
			for(auto v2 : e[j])
				if(v2!=v)mx[j]=max(mx[j],mx[v2]+1);
			for(auto v2 : e[v])
				mx[v]=max(mx[v],mx[v2]+1);
			dfs(v,j);
			mx[j]=pm,mx[v]=pmv;
		}
}
void solve3(){
	init(1,0,1);
	dfs(1,0);
	for(int i=1;i<=Q;++i)
		printf("%d\n",ans[i]);
	
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	type=read(),n=read();
	for(int i=1,u,v;i<n;++i){
		u=read(),v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	init(1,0,1);
	Q=read();
	for(int i=1;i<=Q;++i){
		int s=read(),t=read(),ox=read(),oy=read(),r=read();
		vector<int>s1,s2;
		if(ox)s1=lj(s,t);else s1.push_back(s);
		if(oy)s2=lj(s,t);else s2.push_back(t);
		for(auto x : s1)
			for(auto y : s2){
				if(type==2)ans[i]+=(x==y);
				else q[x].push_back({y,r,i});
			}	
	}
	if(type==1){
		solve1();
		return 0;
	}
	if(type==2){
		solve2();
		return 0;
	}
	if(type==3||type==4){
		solve3();
		return 0;
	}
	for(int j=1;j<=n;++j){
		for(int i=1;i<=n;++i){
			if(!v[i].size())break;
			v[i].clear();
		}
		init(j,0,1);
		int idx(0);
		for(int i=1;i<=n;++i){
			if(!v[i].size())break;
			for(auto x : v[i])
				sort(e[x].begin(),e[x].end(),cmp);
			sort(v[i].begin(),v[i].end(),cmp);
			int pre(0);
			for(int k=v[i].size()-1;k>=0;--k){
				if(!pre||cmp(v[i][k],pre))rk[v[i][k]]=++idx;
				else rk[v[i][k]]=idx;
				pre=v[i][k];
			}
		}
		for(int i=1;i<=n;++i)
			p[i]=rk[i];
		sort(p+1,p+1+n);
		for(auto x : q[j]){
			int t=upper_bound(p+1,p+1+n,rk[x.y])-p-1;
			t=n-t+1;
//			printf("%d %d %d\n",x.y,j,n-(upper_bound(p+1,p+1+n,rk[x.y])-p-1)+1);
			ans[x.id]+=(t<=x.r);
		}
	}
	for(int i=1;i<=Q;++i)
		printf("%d\n",ans[i]);
	return 0;
}

