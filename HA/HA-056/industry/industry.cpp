#include<bits/stdc++.h>
using namespace std;
#define N 100100
struct point{
	int next,to;
}q[N<<1];
int head[N],cnt=-1;
void add(int u,int v){
	q[++cnt]={head[u],v};
	head[u]=cnt;
}
int c,n,m,s,t,os,oy,r,ans=0;
string p[N];
void dfs(int u,int f){
	for(int i=head[u];i!=-1;i=q[i].next){
		priority_queue<string> qu;
		int to=q[i].to;
		if(to==f) continue;
		dfs(to,u);
		for(int j=head[u];j!=-1;j=q[j].next){
			int tu=q[j].to;
			if(tu==f) continue;
			if(p[tu].empty()) p[tu]="0";
			qu.push(p[tu]);
		}
		p[u]="{";
		while(!qu.empty()){
			p[u]+=qu.top();
			qu.pop();
		}
		p[u]+="}";
	}
}
void solve(int s,int t){
	int res=1;
	dfs(s,0);
	for(int i=1;i<=n;i++){
		res+=(p[i]>p[t]);
		if(res>r) break;
	}
	if(res<=r) ans++;
	for(int i=1;i<=n;i++) p[i].clear();
}
vector<int>rd;
bool pd=0;
void fd(int u,int f){
	if(u==t){
		pd=1;
		rd.push_back(u);
		return;
	}
	for(int i=head[u];i!=-1;i=q[i].next){
		int to=q[i].to;
		if(to==f) continue;
		fd(to,u);
		if(pd){
			rd.push_back(u);
			return;
		}
	}
}
void solve2(int s){
	dfs(s,0);
	for(int j=0;j<rd.size();j++){
		int res=1;
		for(int k=1;k<=n;k++){
		res+=(p[k]>p[rd[j]]); 	
		if(res>r) break;				
		}
		if(res<=r) ans++;
	}
	for(int j=1;j<=n;j++) p[j].clear();
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	memset(head,-1,sizeof(head));
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>os>>oy>>r;
		if(os==0&&oy==0){
			solve(s,t);
			cout<<ans<<endl;
			ans=0;
		}
		else if(os==1&&oy==0){
			fd(s,0);
			for(int j=0;j<rd.size();j++){
				solve(rd[i],t);
			}
			cout<<ans<<endl;
			ans=0;
		}
		else if(os==0&&oy==1){
			fd(s,0);
			solve2(s);
			cout<<ans<<endl;
			ans=0;
		}
		else{
			fd(s,0);
			for(int i=0;i<rd.size();i++)
			solve2(rd[i]);
			cout<<ans<<endl;
			ans=0;
		}
		rd.clear();
	}
	return 0;
}