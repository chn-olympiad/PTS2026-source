#include "perm.h"
#include<bits/stdc++.h>
using namespace std; 
const int INF=1000000000;
int C; 
struct pa{
	int ll,rr;
};
void init(int c, int t) {
    C=c;
    return;
}
int a[30150];
std::vector<int> subB(int n){
	//std::cout<<"*";
	int m=1,pos=0;
	while(m!=0&&pos<n-1){
		//std::cout<<"!";
		a[pos]=query(pos+1,n-1);
		m=a[pos++];
	}
	m=1,pos=n-1;
	while(m!=0&&pos>0){
		//std::cout<<"^";
		a[pos]=query(0,pos-1);
		m=a[pos--];
	}
	vector<int>vec;
	for(int i=0;i<n;i++)vec.push_back(a[i]);
	return vec;
}
bool vis[30150];
int pl[30150],pr[30150];
int tot=-1;
int h[20000050],nxt[20000050];
int cur[20000050],d[20000050];
struct edge{
	int u,v,w;
}e[20000050];
int s,t; 
void add(int u,int v,int w){
	e[++tot].u=u;e[tot].v=v;e[tot].w=w;
	nxt[tot]=h[u];
	h[u]=tot;
}
int maxflow=0;
inline int dfs(int u,int minf){
	if(u==t||minf==0)return minf;
	int f,flow=0;
	for(int i=cur[u];i!=-1;i=nxt[i]){
		cur[u]=i;
		int v=e[i].v,w=e[i].w;
		if(d[v]==d[u]+1&&(f=dfs(v,min(minf,w)))){
			flow+=f;
			e[i].w-=f;
			e[i^1].w+=f;
			minf-=f;
			if(minf==0)return flow;
		}
	}
	return flow;
}
bool bfs(){
	memset(d,-1,sizeof(d));
	d[s]=0;
	queue<int>q;
	q.push(s);
	while(!q.empty()){
		int u=q.front();
		q.pop();
		for(int i=h[u];i!=-1;i=nxt[i]){
			int v=e[i].v,w=e[i].w;
			if(w!=0&&d[v]==-1){
				d[v]=d[u]+1;
				q.push(v);
			}
		}
	}
	return d[t]!=-1;
}
void dinic(int n){
	maxflow=0;
	while(bfs()){
		//std::cout<<maxflow<<" "<<d[t]<<"\n"; 
		for(int i=1;i<=n+n+2;i++)cur[i]=h[i];
		maxflow+=dfs(s,INF);
	}
}
std::vector<int> subAC(int n){
	memset(vis,0,sizeof(vis)); 
	map<int,int>mp;
	mp.clear();
	s=n+n+1,t=n+n+2;
	memset(h,-1,sizeof(h));
	vector<int>vec;
	for(int i=0;i<n;i++)a[i]=-1;
	int p=0;
	while(p<n){
		if(!mp[p])mp[p]=query(0,p);
		int qu=mp[p];
		if(qu!=0)break;
		p++;
	}
	a[p]=0;
	pl[0]=pr[0]=p;
	vis[p]=1;
	int l=p,r=p;
	for(int x=1;x<n;x++){
		if(!mp[n*l+r])mp[n*l+r]=query(l,r);
		//std::cout<<x<<" "<<l<<" "<<r<<"\n";
		if(mp[n*l+r]!=x){
			pl[x]=l;
			pr[x]=r;
			continue;
		}
		bool fl=0;
		int nl=l-1,nr=r+1;
		while(nl>=0){
			if(!mp[n*nl+r])mp[n*nl+r]=query(nl,r); 
			int qu=mp[n*nl+r];
			if(qu!=x){
				fl=1;
				break;
			}
			nl--;
		}
		if(fl==1){
			pl[x]=pr[x]=nl;a[nl]=x;
			vis[nl]=1;
			l=nl;
			continue;	
		}
		while(nr<n){
			if(!mp[n*l+nr])mp[n*l+nr]=query(l,nr);
			int qu=mp[n*l+nr];
			if(qu!=x){
				fl=1;
				break;
			}
			nr++;
		}
		if(fl==1){
			pl[x]=pr[x]=nr;
			vis[nr]=1;
			a[nr]=x;
			r=nr;
		}
		//if(l==0&&r==n-1)break;
	}
	/*for(int i=0;i<n;i++){
		if(vis[i]==0){
			int now=pl[i];
			while(a[now]!=-1&&now<pr[i])now++;
			a[now]=i;
		}
	}*/
	
	/*for(int i=0;i<n;i++){
		std::cout<<pl[i]<<" "<<pr[i]<<"\n";
	}*/
	for(int i=0;i<n;i++){
		for(int j=pl[i];j<=pr[i];j++){
			if(vis[j]==1)continue;
			//std::cout<<i<<" "<<j<<"\n";
			add(i+1,j+n+1,1);
			add(j+n+1,i+1,0);
		}
	}
	//std::cout<<"finish";
	for(int i=1;i<=n;i++)add(s,i,1),add(i,s,0);
	for(int i=n+1;i<=n*n;i++)add(i,t,1),add(t,i,0);
	dinic(n);
	int cnt=0;
	for(int i=1;i<=n;i++){
		bool fll=0;
		for(int j=h[i];j!=-1;j=nxt[j]){
			if(e[j].w==0)cnt++,a[e[j].v-n-1]=i-1;
		}
	}
	for(int i=0;i<n;i++)vec.push_back(a[i]);
	return vec;
}
std::vector<int> perm(int n) {
	if(C==11||C==12){
		return subB(n);
	}
	return subAC(n); 
}
