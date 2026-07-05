#include<bits/stdc++.h>
using namespace std;
const int N=55,K=2005;
string s;
vector<int> G[1300];
bitset<K> dp[K+N][1300][2];
int cid,T,n,k,tot,np,fail[1300],ch[1300][2],len[1300];
struct node {int a,b,c,d,e;};vector<node> ve[K+N][1300][2];
void insert(string s) {
	int u=0;
	for(int i=0; i<s.size(); i++) {
		if(!ch[u][s[i]-'0']) ch[u][s[i]-'0']=++tot;
		u=ch[u][s[i]-'0'];
	}
	len[u]=s.size(),np=u;
}
void build_fail() {
	queue<int> q;
	for(int i=0; i<2; i++) if(ch[0][i]) q.push(ch[0][i]);
	while(!q.empty()) {
		int u=q.front();
		q.pop();
		for(int i=0; i<2; i++) {
			if(ch[u][i]) fail[ch[u][i]]=ch[fail[u]][i],q.push(ch[u][i]);
			else ch[u][i]=ch[fail[u]][i];
		}
	}
}
void dfs(int u,int pre) {
	len[u]=max(len[u],len[pre]);
	for(int v:G[u]) dfs(v,u);
}
void work() {
    for(int i=0; i<=tot; i++) fail[i]=ch[i][0]=ch[i][1]=len[i]=0;tot=0;
    cin>>n>>k>>s;
    string t="";
    for(int i=0; i<n; i++) {
    	t=s[i]+t;
    	insert(t);
	}
	build_fail();
	for(int i=0; i<=tot; i++) G[i].clear();
	for(int i=1; i<=tot; i++) G[fail[i]].push_back(i);
	dfs(1,0);
	for(int i=0; i<=k+n; i++) for(int u=0; u<=tot; u++) for(int tp=0; tp<2; tp++) dp[i][u][tp].reset(),ve[i][u][tp].clear();
	dp[0][0][0][0]=1;
	for(int i=0; i<k+n; i++) {
		for(int u=0; u<=tot; u++) for(int tp=0; tp<2; tp++) {
			int v=ch[u][tp];
			if(len[v]==n||s[len[v]]=='0') {
				dp[i+1][v][0]|=(dp[i][u][0]<<len[v]-(len[v]==n));
				dp[i+1][v][1]|=(dp[i][u][1]<<len[v]-(len[v]==n));
				ve[i+1][v][0].push_back((node){i,u,0,len[v]-(len[v]==n),tp});
				ve[i+1][v][1].push_back((node){i,u,1,len[v]-(len[v]==n),tp});
				if(v==np) dp[i+1][v][1]|=(dp[i][u][0]<<len[v]-(len[v]==n)),ve[i+1][v][1].push_back((node){i,u,0,len[v]-(len[v]==n),tp});
			} else {
				dp[i+1][v][0]|=(dp[i][u][0]<<i+1);
				dp[i+1][v][1]|=(dp[i][u][1]<<i+1);
				ve[i+1][v][0].push_back((node){i,u,0,i+1,tp});
				ve[i+1][v][1].push_back((node){i,u,1,i+1,tp});
				if(v==np) dp[i+1][v][1]|=(dp[i][u][0]<<i+1),ve[i+1][v][1].push_back((node){i,u,0,i+1,tp});
			}
		}
	}
	for(int i=0; i<=k+n; i++) for(int j=0; j<=tot; j++) if(dp[i][j][1][k]) {
		string ans="";
		int a=i,b=j,c=1,d=k;
		while(a||b||c) {
			for(auto [aa,bb,cc,dd,ee]:ve[a][b][c]) {
				if(dd<=d&&dp[aa][bb][cc][d-dd]) {
					a=aa,b=bb,c=cc,d-=dd,ans+=ee+'0';
					break;
				}
			}
		}
		cout<<ans<<"\n";
		return;
	}
	cout<<"Impossible\n";
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);
    cin>>cid>>T;
    while(T--) work();
    return 0;
}
