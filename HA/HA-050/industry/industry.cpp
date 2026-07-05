#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll in(){
	ll x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9')f=(c=='-')?(-1):(f),c=getchar();
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return x*f;
}
void out(ll x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)out(x/10);
	putchar((x%10)^48);
}
const int N=1e5+5;
int c,n,m,s,t;

struct edge{
	int nxt,to;
}e[N<<1];
int idx,head[N];
void add(int u,int v){
	e[++idx].to=v;
	e[idx].nxt=head[u];
	head[u]=idx;
}

vector<int> pt;
bool fl(int u,int fa){
	if(u==t){
		pt.push_back(u);
		return 1;
	}
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa)continue;
		if(fl(v,u)){
			pt.push_back(u);
			return 1;
		}
	}
	return 0;
}

struct node{
	int u,dis;
}p[N];
int dis[N];
void DFS(int u,int fa){
	dis[u]=1;
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa)continue;
		DFS(v,u);
		dis[u]+=dis[v];
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=in();
	n=in();
	int u,v;
	for(int i=1;i<n;i++){
		u=in();v=in();
		add(u,v);add(v,u);
	}
	m=in();
	int ox,oy,r;
	while(m--){
		s=in();t=in();ox=in();oy=in();r=in();
		//if(ox||oy){
		//	fl(s,s);
		//}
			DFS(s,s);
			int rk=1;
			for(int i=1;i<=n;i++){
				if(dis[i]>dis[t])rk++;
			}	
			if(rk<=r)out(1);
			else out(0);
			puts("");
	}
	return 0;
}
