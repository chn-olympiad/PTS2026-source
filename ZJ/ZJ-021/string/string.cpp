#include <bits/stdc++.h>
using namespace std;
int ID;
int n,k;
string s;
int son[40005][2],cnt,fail[40005];
int mp[40005];
queue<int>q;
vector<vector<vector<pair<int,int> > > >dp[2];
vector<vector<pair<int,int> > >nu;
vector<vector<int> >vis[2];
int get(string ans){
	int m=ans.size();
	int res=0,flag=0;
	for(int i=0;i<m;i++){
		for(int j=i;j<m;j++){
			if(ans[j]!=s[j-i]){
				if(ans[j]=='0') res+=m-j;
				break;
			}
			if(j-i==n-1){flag=1;break;}
			res++;
		}
	}
	return res*flag;
}
void solve(){
	cin>>n>>k>>s;
	if(s=="0"){cout<<"Impossible\n";return;}
	s+="0";
	int res=n-1;
	for(int i=1;i<n;i++){
		for(int j=i;j<n;j++){
			if(s[j]!=s[j-i]){
				if(s[j]=='0') res+=n-j;
				break;
			}
			else res++;
		}
	}
	if(res>k){cout<<"Impossible\n";return;}
	for(int i=0;i<=cnt;i++) son[i][0]=son[i][1]=mp[i]=fail[i]=0;
	cnt=0;
	for(int i=n-1;i>=0;i--){
		int now=0;
		for(int j=i;j>=0;j--){
			int x=s[j]-'0';
			if(!son[now][x]) son[now][x]=++cnt;
			now=son[now][x];
			if(j==0) mp[now]=i+1;
		}
	}
	if(son[0][0]) q.push(son[0][0]);
	if(son[0][1]) q.push(son[0][1]);
	while(!q.empty()){
		int u=q.front();mp[u]=max(mp[u],mp[fail[u]]),q.pop();
		for(int i=0;i<2;i++){
			int v=son[u][i];
			if(v) fail[v]=son[fail[u]][i],q.push(v);
			else son[u][i]=son[fail[u]][i];
		}
	}
	nu.resize(cnt+1),vis[0].resize(cnt+1);
	for(int i=0;i<=cnt;i++) nu[i].assign(k+1,make_pair(0,0)),vis[0][i].assign(k+1,0);
	vis[1]=vis[0];
	dp[0].clear(),dp[1].clear();
	dp[0].emplace_back(nu),dp[1].emplace_back(nu);
	dp[0][0][0][0]=make_pair(0,1),vis[0][0][0]=1;
	int t=0;
	int _op=1,_x=0,_y=k;
	while(1){
		dp[0].emplace_back(nu),dp[1].emplace_back(nu);
		int flag=0;
		for(int i=0;i<=cnt;i++) if(dp[1][t][i][k].second){
			_x=i,flag=1;
			break;
		}
		if(flag) break;
		for(int op:{0,1}) for(int i=0;i<=cnt;i++) for(int j=0;j<=k;j++) if(dp[op][t][i][j].second){
			for(int x:{0,1}){
				int p=son[i][x];
				int lcp=mp[p];
				int val=(s[lcp]=='0')?min(lcp,n-1):(t+1);
				if(j+val<=k){
					if(!vis[op|(lcp==n)][p][j+val]) flag=1,vis[op|(lcp==n)][p][j+val]=1;
					dp[op|(lcp==n)][t+1][p][j+val]=make_pair(x?(i+1):(-i-1),op?(j+1):(-j-1));
				}
			}
		}
		if(!flag){
			cout<<"Impossible\n";
			return;
		}
		t++;
	}
	string ans="";
	for(int tt=t;tt>=1;tt--){
		pair<int,int> tmp=dp[_op][tt][_x][_y];
		ans+=char((tmp.first>0)+'0');
		_op=tmp.second>0;
		_x=abs(tmp.first)-1,_y=abs(tmp.second)-1;
	}
	cout<<ans<<"\n";
	assert(get(ans)==k);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int Ca;cin>>ID>>Ca;while(Ca--)solve();
	// cerr<<clock()*1.0/CLOCKS_PER_SEC<<"\n";
	return 0;
}