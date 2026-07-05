#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int MAXN=1e5+5,mod=998244353,inf=0x3f3f3f3f;
typedef long long ll;
struct sets{
	vector<sets> v;
	bool operator>(const sets& o) const{
		auto t1=v,t2=o.v;
		if(t2.empty())
			return !t1.empty();
		sort(t1.begin(),t1.end(),greater<sets>());
		sort(t2.begin(),t2.end(),greater<sets>());
		int len=min(t1.size(),t2.size());
		for(int i=0;i<len;i++)
			if(t1[i]>t2[i])
				return 1;
		return len!=t1.size();
	}
	bool operator==(const sets& o) const{
		auto t1=v,t2=o.v;
		if(t1.size()!=t2.size())
			return 0;
		int len=t1.size();
		for(int i=0;i<len;i++)
			if(!(t1[i]==t2[i]))
				return 0;
		return 1;
	}
	bool operator<(const sets& o) const{
		return !((*this)==o)&&!((*this)<o);
	}
};
typedef pair<sets,int> pir;
int id;
int n,m;
struct EDGE{
	int to,next;
}e[MAXN<<1];
int cnt=0,head[MAXN],d[MAXN];
inline void addedge(int u,int v){
	++d[u];
	e[++cnt]={v,head[u]};
	head[u]=cnt;
}
int rt;
#define toi (e[i].to)
#define fore(now,i) for(int i=head[now];i;i=e[i].next)
int f[MAXN][21],dp[MAXN];
void dfs(int now,int fa){
	dp[now]=dp[fa]+1;
	f[now][0]=fa;
	for(int i=1;(1<<i)<dp[now];++i)
		f[now][i]=f[f[now][i-1]][i-1];
	fore(now,i){
		if(toi==fa)
			continue;
		dfs(toi,now);
	}
}
int LCA(int x,int y){
	if(dp[x]<dp[y])
		swap(x,y);
	for(int t=dp[x]-dp[y],i=0;t;t>>=1,i++)
		if(t&1)
			x=f[x][i];
	if(x==y)
		return x;
	for(int i=20;i>=0;i--)
		if(f[x][i]!=f[y][i])
			x=f[x][i],y=f[y][i];
	return f[x][0];
}
inline int dis(int x,int y,int lca){
	return dp[x]+dp[y]-(dp[LCA(x,y)]<<1)+1;
}
sets s[MAXN];
pir p[MAXN];
int dfncnt=0;
void dfs1(int now,int fa){
	fore(now,i){
		if(toi==fa)
			continue;
		dfs1(toi,now);
		s[now].v.push_back(s[toi]);
	}
	p[++dfncnt]={s[now],now};
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	cin>>id>>n;
//	id=1;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		addedge(u,v);
		addedge(v,u);
	}
	dfs(1,1);
	for(int i=1;i<=n;i++)
		if(d[i]>1){
			rt=i;
			break;
		}
	cin>>m;
	for(int i=1,s,t,op1,op2,r;i<=m;i++){
		cin>>s>>t>>op1>>op2>>r;
		if(id==1){
			int lca=LCA(s,t);
			int sum=dis(s,t,lca),in=((LCA(s,rt)==rt)&&(LCA(t,rt)==rt)&&(LCA(lca,rt)==lca));
			if(s==t)
				op1=op2=0;
			if(!op1){
				if(!op2){
					if(s==rt&&t==rt)
						cout<<"1\n";
					else if(s==rt||t==rt)
						cout<<(r>=2)<<"\n";
					else
						cout<<(r>=3)<<"\n";
					continue;
				}
				if(s==rt){
					if(r==1)
						cout<<"1\n";
					else
						cout<<sum<<"\n";
				}else{
					if(r>=3)
						cout<<sum<<"\n";
					else if(r==2)
						cout<<1+in<<"\n";
					else
						cout<<"1\n";
				}
			}else{
				if(!op2){
					if(!in)
						cout<<(r>=3)*(sum-1)+1<<"\n";
					else{
						if(t!=rt)
							cout<<(r>=3)*(sum-2)+(r>=2)+1<<"\n";
						else
							cout<<(r>=3)*(sum-1)+1<<"\n";
					}
				}else{
					if(!in){
						if(r>=3)
							cout<<sum*sum<<"\n";
						else
							cout<<sum<<"\n";
					}else{
						if(r>=3)
							cout<<sum*sum<<"\n";
						else if(r==2)
							cout<<sum-1+sum<<"\n";
						else
							cout<<sum<<"\n";
					}
				}
			}
		}else{
			dfs1(s,s);
			sort(p+1,p+n+1,greater<pir>());
			for(int i=1,lastrk=1;i<=n;i++){
				if(p[i].second==t){
					cout<<(((p[i].first==p[i-1].first)?lastrk:i)<=r)<<"\n";
					break;
				}
				if(!(p[i].first==p[i-1].first))
					lastrk=i;
			}
		}
	}
	return 0;
}
