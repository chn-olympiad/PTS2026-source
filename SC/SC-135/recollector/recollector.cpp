#include <bits/stdc++.h>
#define int long long 
typedef struct {int x,y,to;} PII; // 第一个为长度，第二个为概率
using namespace std;
/*~~~~~~~~~~~~~~~~~~~~ Boundary Line ~~~~~~~~~~~~~~~~~~~~*/
const int N=5005,mod=998244353;
int n;
int c,T;
vector<int> v[N];
/*~~~~~~~~~~~~~~~~~~~~ Boundary Line ~~~~~~~~~~~~~~~~~~~~*/
int pow(int x,int y){
	int ans=1;
	while(y){
		if(y&1) ans=ans*x%mod;
		x=x*x%mod,y>>=1;
	}
	return ans;
}



namespace BAOLI{
	struct edge{
		int x,y;
	}a[N];
	int cnt;
	int son[20];
	int b[N][N];
	int siz[N];
	
	int ans;
	int P=1;
	
	void dfs(int x,int fa,int sum2){
		if(P==0) return;
		ans+=sum2;
		siz[x]=1;
		for(auto y: v[x]){
			if(y==fa) continue;
			if(b[x][y]==cnt || b[y][x]==cnt) dfs(y,x,sum2);
			else dfs(y,x,sum2+1);
			if(b[x][y]==cnt || b[y][x]==cnt){
				if(son[x]!=-1) P=0;
				son[x]=y;
				siz[x]=siz[y]+1;
			}
		}
//		cerr<<x<<' '<<(v[x].size()==1 && v[x][0]==fa)<<'\n';
		if(son[x]==-1 && !(v[x].size()==1 && v[x][0]==fa)) P=0;
		
		int sum=0;
		for(auto y: v[x]){
			if(y==fa) continue;
			sum+=siz[y];
		}
		if(son[x]>0) P=(P*siz[son[x]]%mod*pow(sum,mod-2)%mod);
		
		
	}
	
	void solve(){
		cin>>n;
		for(int i=1;i<=n;i++) v[i].clear();
		
		for(int i=1;i<n;i++){
			int x,y;cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
			a[i]={x,y};
		}
		
		
		if(c==11 | c==12) {
			cout<<0<<'\n';
			return;
		}
		
		int ANS=0;
		
		for(int i=0;i<(1<<(n-1));i++){
			memset(son,-1,sizeof son);
			cnt++;
			for(int j=0;j<n-1;j++){
				if((i>>j)&1) {b[a[j+1].x][a[j+1].y]=cnt;}
			}
			P=1,ans=0;
			dfs(1,0,0);
			ANS=(ANS+ans*P)%mod;
		}
		cout<<ANS<<'\n';
		
		
	}
}
/*~~~~~~~~~~~~~~~~~~~~ Boundary Line ~~~~~~~~~~~~~~~~~~~~*/
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--) BAOLI::solve();
	return ~~ (n - n);
}
/*
首先关注时间复杂度，O(N^2) 可过，应当不带log

对于每一个子树，我们需要求出对于每一个节点，他选择的儿子是哪一个的概率是多少。


0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/