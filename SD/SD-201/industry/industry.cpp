#include <bits/stdc++.h>
#define ll long long
#define lowbit(x) (x&-x)
#define N 200005
//#define mod 3
using namespace std;

int c,n,q;
vector<int> mp[N];
namespace jh{
	int rt;
	int check(int x,int y,int r){
		if(y==x)return 1;
		if(r==1)return 0;
		if(y==rt||x==rt)return 1;
		if(r==2)return 0;
		return 1;
	}
	void sol(){
		rt=1;
		for(int i=1;i<=n;++i){
			if(mp[i].size()>1){
				rt=i;break;
			}
		}
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> p1,p2;
			int ans=0;
			vector<int> lu;
			if(s==t){
				lu.push_back(s);
			}
			else{
				lu.push_back(s),lu.push_back(t);
				if(s!=rt&&t!=rt){
					lu.push_back(rt);
				}
			}
			if(ox==0)p1.push_back(s);
			else p1=lu;
			if(oy==0)p2.push_back(t);
			else p2=lu;
			for(int u:p1)
				for(int v:p2)
					ans+=check(u,v,r);
			cout<<ans<<'\n';
		}
	}	
};
namespace r_1{
	int dep[N];
	int f[N][20];
	void dfs(int u,int fa){
		f[u][0]=fa;
		dep[u]=dep[fa]+1;
		for(int v:mp[u]){
			if(v==fa)continue;
			dfs(v,u);
		}
	}
	int lca(int u,int v){
		if(dep[u]<dep[v])swap(u,v);
		for(int i=19;i>=0;--i){
			if(dep[f[u][i]]>=dep[v])u=f[u][i];
		}
		if(u==v)return u;
		for(int i=19;i>=0;--i){
			if(f[u][i]!=f[v][i]){
				u=f[u][i],v=f[v][i];
			}
		}
		return f[u][0];
	}
	int dis(int u,int v){
		return dep[u]+dep[v]-2*dep[lca(u,v)]+1;
	}
	void sol(){
		dfs(1,0);
		for(int j=1;j<20;++j){
			for(int i=1;i<=n;++i){
				f[i][j]=f[f[i][j-1]][j-1];
			}
		}
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(s==t)cout<<"1\n";
				else cout<<"0\n";
				continue;
			}
			if(ox==1&&oy==1){
				cout<<dis(s,t)<<'\n';
				continue;
			}
			cout<<"1\n";
		}
	}	
};
namespace r_2{
	int dep[N];
	int wai[N];
	int ff[N];
	vector<int> ji[N],cha[N];
	int dep2[N];
	void dfs(int u,int fa){
		dep[u]=1;
		ff[u]=fa;
		for(int v:mp[u]){
			if(v==fa)continue;
			dfs(v,u);
			dep[u]=max(dep[u],dep[v]+1);
		}
	}
	void dfs2(int u,int fa){
		multiset<int> s;
		for(int v:mp[u]){
			if(v==fa)continue;
			s.insert(dep[v]);
		}
		s.insert(wai[u]);
		for(int v:mp[u]){
			if(v==fa)continue;
			s.erase(s.find(dep[v]));
			wai[v]=(*prev(s.end()))+1;
			s.insert(dep[v]);
		}
		for(int v:mp[u]){
			if(v==fa)continue;
			dfs2(v,u);
		}
	}
	void ss(int u,int fa){
		ji[u].clear();
		dep2[u]=1;
		for(int v:mp[u]){
			if(v==fa)continue;
			ss(v,u);
			dep2[u]=max(dep2[u],dep2[v]+1);
			ji[u].push_back(v);
		}
		cha[dep2[u]].push_back(u);
	}
	int rk[N];
	bool cmp1(int u,int v){
		return rk[u]>rk[v];
	}
	int bi(int u,int v){//-1 < 0=  1  >
		for(int i=0;i<min(ji[u].size(),ji[v].size());++i){
			int x=ji[u][i],y=ji[v][i];
			if(rk[x]<rk[y])return -1;
			if(rk[x]>rk[y])return 1;
		}
		if(ji[u].size()<ji[v].size())return -1;
		if(ji[u].size()>ji[v].size())return 1;
		return 0;
	}
	bool cmp2(int u,int v){
		return bi(u,v)==-1;
	}
	void sol(){
		dfs(1,0);
		wai[1]=0;
		dfs2(1,0);
		int rt=-1;
		for(int i=1;i<=n;++i){
			int maxn=wai[i];
			for(int v:mp[i]){
				if(v==ff[i])continue;
				maxn=max(maxn,dep[v]);
			}
			int sum=0;
			if(wai[i]==maxn)++sum;
			for(int v:mp[i]){
				if(v==ff[i])continue;
				if(dep[v]==maxn)++sum;
			}
			if(sum>=2){
				rt=i;
			}
		}
		if(rt!=-1){
			ss(rt,0);
			int lst=0;
			for(int i=1;i<=n;++i){
				if(cha[i].empty())continue;
				vector<int> p;
				for(int u:cha[i]){
					sort(ji[u].begin(),ji[u].end(),cmp1);
					p.push_back(u);
				}
				sort(p.begin(),p.end(),cmp2);
				rk[p[0]]=lst+1;
				for(int j=1;j<p.size();++j){
					if(bi(p[j-1],p[j])==0)rk[p[j]]=rk[p[j-1]];
					else rk[p[j]]=rk[p[j-1]]+1;
				}
				lst=rk[p.back()];
				cha[i].clear();
			}
		}
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
//			if(q==0){
//				cerr<<s<<" "<<t<<" "<<r<<"pp\n";
//			}
			if(s==t){
				cout<<"1\n";
				continue;
			}
			bool fg=0;
			for(int v:mp[s]){
				if(v==t)fg=1;
			}
			if(!fg){
				cout<<"0\n";
				continue;
			}
			if(s==rt){
				int maxn=0;
				for(int v:mp[s])maxn=max(maxn,rk[v]);
//				cerr<<s<<' '<<t<<' '<<rk[t]<<' '<<rk[15546]<<' '<<maxn<<"oo\n";
//				cerr<<ff[s]<<' '<<wai[s]<<'\n';
//				for(int v:mp[s]){
//					if(v==ff[s])continue;
//					cerr<<v<<" "<<dep[v]<<'\n';
//				}
				if(rk[t]==maxn){
					cout<<"1\n";
				}
				else cout<<"0\n";
				continue;
			}
			int zhi=0,maxn=0;
			for(int v:mp[s]){
				if(v==ff[s]){
					if(t==v)zhi=wai[s];
					else
					maxn=max(maxn,wai[s]);
					continue;
				}
				if(t==v)zhi=dep[v];
				else
				maxn=max(maxn,dep[v]);
			}
//			if(maxn==zhi){
//				cerr<<s<<" "<<t<<' '<<maxn<<"oo\n";
//				for(int v:mp[s]){
//					if(v==ff[s])cerr<<v<<' '<<wai[s]<<"p\n";
//					else cerr<<v<<" "<<dep[v]<<"oo\n";
//				}
//			}
			if(maxn<zhi)cout<<"1\n";
			else cout<<"0\n";
		}
	}	
};
namespace n_2{
	int ff[N];
	int dep[N];
	vector<int> ji[N],cha[N];
	void dfs(int u,int fa){
		ff[u]=fa;
		dep[u]=1;
		ji[u].clear();
		for(int v:mp[u]){
			if(v==fa)continue;
			dfs(v,u);
			dep[u]=max(dep[u],dep[v]+1);
			ji[u].push_back(v);
		}
		cha[dep[u]].push_back(u);
	}
	int rk[N];
	bool cmp1(int u,int v){
		return rk[u]>rk[v];
	}
	int bi(int u,int v){//-1 < 0=  1  >
		for(int i=0;i<min(ji[u].size(),ji[v].size());++i){
			int x=ji[u][i],y=ji[v][i];
			if(rk[x]<rk[y])return -1;
			if(rk[x]>rk[y])return 1;
		}
		if(ji[u].size()<ji[v].size())return -1;
		if(ji[u].size()>ji[v].size())return 1;
		return 0;
	}
	bool cmp2(int u,int v){
		return bi(u,v)==-1;
	}
	void sol(){
		while(q--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			dfs(s,0);
			int lst=0;
			for(int i=1;i<=n;++i){
				if(cha[i].empty())continue;
				vector<int> p;
				for(int u:cha[i]){
					sort(ji[u].begin(),ji[u].end(),cmp1);
					p.push_back(u);
				}
				sort(p.begin(),p.end(),cmp2);
				rk[p[0]]=lst+1;
				for(int j=1;j<p.size();++j){
					if(bi(p[j-1],p[j])==0)rk[p[j]]=rk[p[j-1]];
					else rk[p[j]]=rk[p[j-1]]+1;
				}
				lst=rk[p.back()];
				cha[i].clear();
			}
			int pai=1;
			for(int i=1;i<=n;++i){
				if(i==t)continue;
				if(rk[i]>rk[t])++pai;
			}
			if(pai<=r)cout<<"1\n";
			else cout<<"0\n";
		}
	}	
};
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;++i){
		int u,v;
		cin>>u>>v;
		mp[u].push_back(v);
		mp[v].push_back(u);
	}
	cin>>q;
	if(c==1){
		jh::sol();
		return 0;
	}
	if(c==2){
		r_1::sol();
		return 0;
	}
	if(c>=3&&c<=4){
		r_2::sol();
		return 0;
	}
	n_2::sol();
	return 0;
}
/*
TeamA$2026SX_Day2*AC~
*/
