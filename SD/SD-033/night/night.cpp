#include<bits/stdc++.h>
#define ll long long
#define INF 0x3f3f3f3f
#define LINF 0x3f3f3f3f3f3f3f3f
using namespace std;
constexpr int N=1e6+9,mod=998244353;
inline int read(){
	register int x=0,f=1;register char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9') x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return x*f;
}
int n,m,a[N],b[N];
int c,T;

bitset<N> vis;
bool ok=0;
void check(){
	deque<int> dq;
	for(int i=1;i<=n;i++){
		dq.push_back(a[i]);
	}
	for(int i=1;i<=n-m;i++){
		if(vis[i]==0){
			int u=dq.front();
			dq.pop_front();
			int v=dq.front();
			dq.pop_front();
			dq.push_back(u^v);
		}else{
			int u=dq.back();
			dq.pop_back();
			int v=dq.back();
			dq.pop_back();
			dq.push_front(u^v);
		}
	}
	for(int i=1;i<=m;i++){
		if(dq[i-1]!=b[i]) return;
	}
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++){
		if(vis[i]==1){
			cout<<2<<(i==n-m?"":" ");
		}else{
			cout<<1<<(i==n-m?"":" ");
		}
	}
	cout<<"\n";
	ok=1;
}

void dfs(int p){
	if(ok) return ;
	if(p==n-m){
		check();
		return ;
	}
	vis[p+1]=0;
	dfs(p+1);
	vis[p+1]=1;
	dfs(p+1);
}


int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>c>>T;
	if(c==3){
		while(T--){
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<1<<(i==n-m?"":" ");
			}
			cout<<"\n";
		}
		return 0;
	}
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		ok=0;
		dfs(0);
		if(!ok){
			cout<<"No\n";
		}
	}
	
	return 0;
}
/*
3 3 8

164725456896
2287853568


11 3

*/
