//recollector
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <queue>
#define maxn 2000006
#define inf 2147483647
#define mid (l+r-1)
#define mian main
#define lc now*2
#define rc now*2+1
#define mod 998244353ll

using namespace std;
typedef long long ll;
typedef pair<int,int> pii;

//dijst]nope

//priority_queue<pii,vector<pii>,greater<pii> > list;
ll tot=1,vis[maxn],head[maxn],possi[maxn],revpossi[maxn],to[maxn],nxt[maxn],hedges[maxn],ans=0;

ll qp(ll n,ll b){
	ll a=n;
	ll answ=1;
	while(b){
		if(b&1){
			answ=answ*a%mod; 
		}
		a=a*a%mod;
		b=b>>1;
	}
	return answ;
}

ll rev(ll i){
	return qp(i,mod-2);
}

ll calculate(int now){
	vis[now]=1;
	ll sum=0,hedge=1;
	for(int it=head[now];it;it=nxt[it]){//ÇÉ¿ËÁ¦ºÃ³Ô 
		if(vis[to[it]]) continue;
		sum+=calculate(to[it]);sum=sum%mod;
		vis[to[it]]=0;
	} 
	int base=rev(sum);
	for(int it=head[now];it;it=nxt[it]){ 
		if(vis[to[it]]) continue;
		
		possi[to[it]]=hedges[to[it]]*rev(sum)%mod;
		revpossi[to[it]]=(mod+1-possi[to[it]])%mod;
		
		hedge+= hedges[to[it]] *possi[to[it]];
		hedge=hedge%mod; 
		
//		cout<<now<<"->"<<to[it]<<':'<<possi[to[it]]<<' '<<hedges[to[it]]<<' '<<hedge<<' '<<sum<<'\n';
	}
	hedges[now]=hedge;
	return hedge;
}

ll dfs(int now,ll ledges){
	vis[now]=1;
	for(int it=head[now];it;it=nxt[it]){
		if(vis[to[it]]) continue;
		dfs(to[it],ledges+revpossi[to[it]]);
//		cout<<to[it]<<':'<<revpossi[to[it]]<<'\n';
	}
	ans+=ledges;ans=ans%mod;
}

void adde(int f,int t){
	nxt[++tot]=head[f];
	to[tot]=t;
	head[f]=tot;
	nxt[++tot]=head[t];
	to[tot]=f;
	head[t]=tot;
}

int c,t,n;

int u,v;
int mian(){
	
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	cin>>c>>t;
	for(int i=0;i<t;i++){
		ans=0;tot=1;
		for(int j=0;j<maxn;j++){
			head[j]=to[j]=nxt[j]=vis[j]=0;
		}
		cin>>n;
		for(int j=1;j<n;j++){
			cin>>u>>v;
			adde(u,v);
		} 
		calculate(1);
		for(int j=0;j<maxn;j++){
			vis[j]=0;
		}
		dfs(1,0);
		cout<<ans<<'\n';
	}
	
	
	return 0;
}

/*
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
