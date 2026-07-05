#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353;
int T,n,mi[5005],ma[5005],sz[5005];
vector<int> t[5005];
ll ans;
int pr[5005][5005],ba[5005][5005],dp[5005][5005];
int llen[5005],rlen[5005],lst[5005],rst[5005],lx[5005],rx[5005],tmp[5005];
ll in[10005];
void dfs(int c,int f){
	if(t[c].size()-(c!=1)==0){dp[c][1]=1,mi[c]=ma[c]=sz[c]=1;return;}
	mi[c]=n,ma[c]=0,sz[c]=1;
	int la=0,len=0;
	for(auto i:t[c])
	if(i!=f){
		dfs(i,c),sz[c]+=sz[i];
		for(int x=mi[i];x<=ma[i];++x)
		for(int y=lst[la];y<=len;++y)
			pr[i][x+y]=(pr[i][x+y]+(ll)dp[i][x]*pr[la][y])%mod;
		lx[i]=la,lst[i]=lst[la]+mi[i],llen[i]=len+ma[i],len+=ma[i],mi[c]=min(mi[c],mi[i]+1),ma[c]=max(ma[c],ma[i]+1),la=i;
	}
	reverse(t[c].begin(),t[c].end());la=ma[c]=len=0;
	for(auto i:t[c])
	if(i!=f){
		for(int x=mi[i];x<=ma[i];++x)
		for(int y=rst[la];y<=len;++y)
		ba[i][x+y]=(ba[i][x+y]+(ll)dp[i][x]*ba[la][y])%mod;
		rx[i]=la,rst[i]=rst[la]+mi[i],rlen[i]=len+ma[i],len+=ma[i],ma[c]=max(ma[c],ma[i]+1),la=i;
		int st=lst[lx[i]]+rst[rx[i]],en=llen[lx[i]]+rlen[rx[i]];
		for(int i=st;i<=en;++i)tmp[i]=0;
		for(int x=lst[lx[i]];x<=llen[lx[i]];++x)
		for(int y=rst[rx[i]];y<=rlen[rx[i]];++y)
			tmp[x+y]=(tmp[x+y]+(ll)pr[lx[i]][x]*ba[rx[i]][y])%mod;
		ll w;
		for(int x=st;x<=en;++x)
		for(int y=mi[i];y<=ma[i];++y){
			//有tmp[x]dp[i][y]y/(x+y)的概率为重边
			w=(ll)tmp[x]*dp[i][y]%mod*in[x+y]%mod;
			ans=(ans+x*w*sz[i])%mod;
			dp[c][y+1]=(dp[c][y+1]+y*w%mod)%mod;
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>T;
	in[1]=1;
	for(int i=2;i<=10000;++i)in[i]=(mod-mod/i)*in[mod%i]%mod;
	while(T--){
		memset(dp,0,sizeof(dp));
		memset(pr,0,sizeof(pr)),memset(ba,0,sizeof(ba));
		pr[0][0]=ba[0][0]=1;
		cin>>n;
		ans=0;
		for(int i=1;i<=n;++i)t[i].clear();
		for(int i=1,x,y;i<n;++i)cin>>x>>y,t[x].emplace_back(y),t[y].emplace_back(x);
		dfs(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}/* 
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
