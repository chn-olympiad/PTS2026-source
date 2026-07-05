#include <bits/stdc++.h>
using namespace std;

namespace zyc{
	#define rep(i,l,r) for(int i=(l);i<=(r);i++)
	#define req(i,l,r) for(int i=(l);i< (r);i++)
	#define per(i,r,l) for(int i=(r);i>=(l);i--)
	#define pb push_back
	const int N=1e5+10,K=17;
	int c,n,u,v,m,s,t,ox,oy,r,rt,cnt;
	vector<int>g[N];
	vector<int>ch;
	
	int sol(int x,int y,int r){//x is root
		int res=0;
		if(x==y)res=1;
		else if(x==rt)res=2;
		else if(y==rt)res=2;
		else res=3;
		return (res<=r);
	}
	void run1(){
		rep(i,1,n){
			if((int)g[i].size()==n-1){
				rt=i;break;
			}
		}
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			cnt=0;
			ch.clear();
			ch.pb(s);
			if(t!=s)ch.pb(t);
			if(s!=rt && t!=rt)ch.pb(rt);
			int l=ch.size();
			if(ox==1 && oy==1){
				req(i,0,l)req(j,0,l)cnt+=sol(ch[i],ch[j],r);
			}else if(ox^oy){
				if(ox==1)//ch(s,t) t
					req(i,0,l)cnt+=sol(ch[i],t,r);
				else 
					req(i,0,l)cnt+=sol(s,ch[i],r);
			}else/* if(ox==0 && oy==0)*/{
				cnt+=sol(s,t,r);
			}
			cout<<cnt<<'\n';
		}
	}
	int fa[N][K+2],dep[N];
	void dfs(int p=1,int f=0){
		fa[p][0]=f,dep[p]=dep[f]+1;
		for(int i=1;fa[p][i-1];i++)fa[p][i]=fa[fa[p][i-1]][i-1];
		for(auto i:g[p])if(i^f)dfs(i,p);
	}
	inline int lca(int a,int b){
		if(dep[a]>dep[b])swap(a,b);
		per(i,K,0)if(dep[fa[b][i]]>=dep[a])b=fa[b][i];
		if(a==b)return a;
		per(i,K,0)if(fa[b][i]^fa[a][i])a=fa[a][i],b=fa[b][i];
		return fa[a][0];
	}
	inline int dis(int a,int b){
		int p=lca(a,b);
		return dep[a]+dep[b]-(dep[p]<<1)+1;
	}
	void run2(){
		dfs();
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			cnt=0;
			if(ox==1 && oy==1){
				cnt=dis(s,t);//num of points
			}else if(ox^oy){
				cnt=1;
			}else/* if(ox==0 && oy==0)*/{
				cnt=(s==t);
			}
			cout<<cnt<<'\n';
		}
	}
	int ans[2010][2010],it;
	bool cmprk(int a,int b){return ans[it][a]<ans[it][b];}
	bool cmpv(int a,int b){//all have fa so don't matter
		int l=min(g[a].size(),g[b].size());
		req(i,0,l){
			if(ans[it][g[a][i]]>ans[it][g[b][i]])return 0;
			if(ans[it][g[a][i]]<ans[it][g[b][i]])return 1;
		}
		if(g[a].size()!=g[b].size())return (g[a].size()<g[b].size());
		return a<b;
	}
	bool eq(int a,int b){
		if(g[a].size()!=g[b].size())return 0;
		req(i,0,(int)g[a].size()){
			if(ans[it][g[a][i]]!=ans[it][g[b][i]])return 0;
		}
		return 1;
	}
	vector<int>d[N];
	void gdep(int p,int f=0){
		dep[p]=1;
		for(auto i:g[p]){
			if(i^f){
				gdep(i,p);
				dep[p]=max(dep[p],dep[i]+1);
			}
		}
		d[dep[p]].pb(p);
	}
	void init(int x){
		gdep(x);
		it=x;
		int now=n,l;
		rep(i,1,n){
			if(!d[i].size())break;
			for(auto j:d[i])sort(g[j].begin(),g[j].end(),cmprk);
			sort(d[i].begin(),d[i].end(),cmpv);
			l=now-d[i].size()+1;//this layer's rk1
			ans[x][d[i][0]]=l;
			req(j,1,(int)d[i].size()){
				if(!eq(d[i][j],d[i][j-1]))l++;
				ans[x][d[i][j]]=l;
			}
			now-=d[i].size();
			d[i].clear();
		}
	}
	void run5(){
		rep(i,1,n)init(i);
		//~ rep(i,1,n){
			//~ rep(j,1,n){
				//~ cout<<ans[i][j]<<' ';
			//~ }
			//~ cout<<'\n';
		//~ }
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			//ox==oy==0
			cout<<int(ans[s][t]<=r)<<'\n';
		}
	}
	int main(){
		cin>>c;
		cin>>n;
		rep(i,1,n)g[i].clear();
		req(i,1,n){
			cin>>u>>v;
			g[u].pb(v),g[v].pb(u);
		}
		if(c==1)run1();
		else if(c==2)run2();
		else if(c>=5 && c<=8)run5();
		return 0;
	}
}


signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	zyc::main();
	
	return 0;
}
