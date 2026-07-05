#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long
#define mod 998244353
#define N 5010
ll fast(ll x){
	if(x==1) return 1;
	x%=mod;
	ll b=mod-2,res=1;
	while(b){
		if(b&1) res=res*x%mod;
		x=x*x%mod;
		b>>=1;
	}
	return res;
}
int c,t,n;
struct point{
	int next,to;
}q[N<<1];
int head[N],cnt=-1,sz[N];
vector<int>p[N],st,res[N];
bool ton[N];
ll ans=0,l[N][N];
ll dp[2][N];
void add(int u,int v){
	++cnt;
	q[cnt].next=head[u];
	q[cnt].to=v;
	head[u]=cnt;
}
void dfs(int u,int f){
	sz[u]=1;
	for(int i=head[u];i!=-1;i=q[i].next){
		int to=q[i].to;
		if(to==f) continue;
		dfs(to,u);
		sz[u]+=sz[to];
	}
}
void bfs(int u){
	queue<int>qu;
	qu.push(u);
	st.push_back(u);
	ton[u]=1;
	while(!qu.empty()){
		int now=qu.front();
		qu.pop();
		for(int i=head[now];i!=-1;i=q[i].next){
			int to=q[i].to;
			if(!ton[to]) st.push_back(to),p[now].push_back(to),ton[to]=1,qu.push(to);
		}
	}
}
void merge(int to,int u){
	for(int i=0;i<=n;i++) dp[0][i]=dp[1][i]=0;
	dp[0][0]=1;
	int cot=1;
	for(int i=0;i<p[u].size();i++){
		if(i==to) continue;
		int now=p[u][i];
		for(int j=0;j<res[now].size();j++)
		for(int k=sz[u];k>=res[now][j];k--){
			if(!dp[cot^1][k-res[now][j]]) continue;
			dp[cot][k]=(dp[cot][k]+dp[cot^1][k-res[now][j]]*l[now][res[now][j]]%mod)%mod;	
		}
		cot^=1;
	}
	int now=p[u][to];
	for(int i=0;i<res[now].size();i++){
		for(int j=1;j<sz[u];j++){
			if(dp[cot^1][j]!=0){
				ll x=((j*fast(j+res[now][i])%mod)*dp[cot^1][j]%mod)*l[now][res[now][i]]%mod;
			ans=(ans+sz[now]*x%mod)%mod;
			l[u][res[now][i]+1]=(l[u][res[now][i]+1]+l[now][res[now][i]]*(1-x+mod)%mod)%mod;	
			if(!ton[res[now][i]+1])	res[u].push_back(res[now][i]+1),ton[res[now][i]+1]=1;		
			}
		}
	}
	if(p[u].size()==1) res[u].push_back(res[now][0]+1),l[u][res[now][0]+1]=1;
}
bool ck=0;
void solve(){ 
   st.clear();
	ans=0;
	cnt=-1;
	memset(q,0,sizeof(q));
	memset(head,-1,sizeof(head));
	for(int i=0;i<=n;i++) ton[i]=sz[i]=0,p[i].clear(),res[i].clear();
	for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) l[i][j]=0;	
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		if(v!=u+1) ck=1;
		add(u,v);
		add(v,u);
	}
	if(!ck){
		cout<<0<<endl;
		return;
	}
	dfs(1,0);
	bfs(1);
	for(int i=0;i<st.size();i++) if(p[st[i]].empty()) res[st[i]].push_back(1),l[st[i]][1]=1;
	for(int i=st.size()-1;i>=0;i--){
		memset(ton,0,sizeof(ton));
		if(!p[st[i]].empty()){
		    for(int j=0;j<p[st[i]].size();j++)
		    {
			merge(j,st[i]);
		    }			
		}
	}cout<<ans<<endl;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){solve();}
	return 0;
}
//0 2 5 1 2 1 3 2 4 2 5 8 1 2 1 3 2 4 2 5 2 6 5 7 3 8
//0 1 8 1 2 1 3 2 4 2 5 2 6 5 7 3 8
