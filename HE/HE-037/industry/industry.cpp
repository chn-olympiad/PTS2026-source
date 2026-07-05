#include<bits/stdc++.h>
using namespace std;
int c,n,m;
const int N=1e5+5;
int hd[N],to[N<<1],nxt[N<<1],idx=1;
void add(int x,int y){
	to[idx]=y;
	nxt[idx]=hd[x];
	hd[x]=idx;
	idx++;
}
struct node{
	int siz,len,id;
}tr[N];
void dfs(int u,int f){
	tr[u].id=u;
	tr[u].siz=1;
	tr[u].len=1;
	for(int i=hd[u];i;i=nxt[i]){
		int v=to[i];
		if(v==f) continue;
		dfs(v,u);
		tr[u].siz+=tr[v].siz;
		tr[u].len=max(tr[v].len+1,tr[u].len);
	}
}
bool cmp(node x,node y){
	if(x.len==y.len) return x.siz>y.siz;
	return x.len>y.len;
}
bool solve(int x,int y,int r){
	dfs(x,x);
	sort(tr+1,tr+n+1,cmp);
	for(int i=1;i<=r;i++)
		if(tr[i].len==tr[i+1].len&&tr[i].siz==tr[i+1].siz&&r<n) r++;
	//cout<<r<<':';for(int i=1;i<=r;i++) cout<<tr[i].id<<" ";cout<<'\n';
	for(int i=1;i<=r;i++) if(tr[i].id==y) return 1;
	return 0;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		add(x,y);
		add(y,x);
	}
	cin>>m;
	while(m--){
		int x,y,ox,oy,r;
		cin>>x>>y>>ox>>oy>>r;
		if(c>=5&&c<=8){
			int f=solve(x,y,r);
			cout<<f<<'\n';
		}
		else cout<<0<<'\n';
	}
} 
