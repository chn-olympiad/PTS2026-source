#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=5009;
const ll p=998244353;
ll n,ans;
vector<int> to[N];
ll sz[N],lf[N];
ll pow(ll a,ll b){
	ll res=1,now=a;
	while(b){
		if(b&1) (res*=now)%=p;
		b>>=1;
		now=now*now%p;
	}
	return res;
}
void dfs(int u,int fa){
	sz[u]=1;
	for(int i=0;i<to[u].size();i++){
		int v=to[u][i];
		if(v==fa) continue;
		dfs(v,u);
		sz[u]+=sz[v];
		lf[u]+=lf[v];
	}
	if(to[u].size()==1&&u!=1){lf[u]=1; return;}
	for(int i=0;i<to[u].size();i++){
		int v=to[u][i];
		if(v==fa) continue;
		if(lf[u]==lf[v]) return;
		ll res=((lf[u]-lf[v])*sz[v]%p)*pow(lf[u],p-2)%p;
		(ans+=res)%=p;
	}
	//cout<<u<<" "<<ans<<endl;
}
int h[N],f[N];
inline void dfsBF(int u,int fa){
	f[u]=fa; sz[u]=1;
	for(int i=0;i<to[u].size();i++){
		int v=to[u][i];
		if(v==fa) continue;
		dfsBF(v,u);
		sz[u]+=sz[v];
	}
}
ll hson[N],len[N],pos=1,con=0;
inline void dfs_calc(int u,int fa){
	len[u]=1;
	ll cnt0=0;
	for(int i=0;i<to[u].size();i++){
		int v=to[u][i];
		if(v==fa) continue;
		dfs_calc(v,u);
		cnt0+=len[v];
		if(v!=hson[u]) con+=sz[v];
	}
	if(sz[u]>=2) pos=(pos*len[hson[u]]%p)*pow(cnt0,p-2)%p;
	len[u]=len[hson[u]]+1;
}
inline void solveBF(){
	dfsBF(1,0);
	//for(int u=1;u<=n;u++) cout<<u<<" "<<f[u]<<" "<<sz[u]<<endl;
	for(int k=0;k<pow(2,n-1);k++){
		pos=1; con=0;
		int kp=k;
		for(int i=2;i<=n;i++){
			h[i]=(kp&1);
			kp>>=1;
		}
		bool valid=1;
		for(int u=1;u<=n;u++){
			int cnt=0;
			for(int i=0;i<to[u].size();i++){
				int v=to[u][i];
				if(v==f[u]) continue;
				if(h[v]) hson[u]=v,cnt++;
			}
			if(cnt!=1&&sz[u]>=2){valid=0; break;}
		}
		if(!valid) continue;
		//cout<<"yes"<<k<<endl;
		dfs_calc(1,0);
		(ans+=pos*con)%=p;
	}
	cout<<(ans%p+p)%p<<endl;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			to[u].push_back(v);
			to[v].push_back(u);
		}
		if(c>=1&&c<=5){
			solveBF();
			ans=0;
			pos=1;con=0;
			for(int u=0;u<=n;u++) to[u].clear();
			for(int i=0;i<=n;i++) hson[i]=len[i]=f[i]=sz[i]=0;
		}else{
			dfs(1,0);
			cout<<(ans%p+p)%p<<endl;
			//for(int u=1;u<=n;u++) cout<<u<<" "<<sz[u]<<" "<<lf[u]<<endl;
			ans=0;
			for(int u=1;u<=n;u++) to[u].clear();
			for(int u=1;u<=n;u++) sz[u]=lf[u]=0;
		}
	}
	return 0;
}
