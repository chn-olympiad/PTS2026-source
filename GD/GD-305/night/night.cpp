#include<bits/stdc++.h>
#define INF 2e18
#define endl '\n'
#define int long long
#define fi first
#define se second
#define pb push_back
#define mem(x,v) memset(x,v,sizeof x)
using namespace std;
const int N = 255;

//12pts
int c,t,n,m;
int a[N],b[N],vl[N],ans[N];
deque <int> v;

void dfs(int stp,int ed){
	if(stp==ed+1){
		if(vl[0]==1)return;
		v.clear();for(int i=1;i<=n;i++)v.pb(a[i]);
		for(int i=1,p;i<=ed;i++){
			if(vl[i]==1)p=v.front(),v.pop_front(),p^=v.front(),v.pop_front(),v.push_back(p);
			if(vl[i]==2)p=v.back(),v.pop_back(),p^=v.back(),v.pop_back(),v.push_front(p);
		}
		for(int i=1;i<=m;i++)if(b[i]!=v[i-1])return;
		ans[0]=1;for(int i=1;i<=ed;i++)ans[i]=vl[i];return;
	}
	vl[stp]=1,dfs(stp+1,ed);
	vl[stp]=2,dfs(stp+1,ed);
	vl[stp]=0;
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
//	freopen("night2.in","r",stdin);
	cin>>c>>t;
	if(c==0||c==1||c==2){
		while(t--){
			cin>>n>>m,ans[0]=0;
			for(int i=1;i<=n;i++)cin>>a[i];
			for(int i=1;i<=m;i++)cin>>b[i]; 
			dfs(1,n-m);
			cout<<(ans[0]?"Yes":"No")<<endl;
			if(ans[0])for(int i=1;i<=n-m;i++)cout<<ans[i]<<" ";
			if(ans[0])cout<<endl;
		}
	}
	if(c==3){
		while(t--){
			cin>>n>>m;int p=0;
			for(int i=1;i<=n;i++)cin>>a[i],p^=a[i];
			for(int i=1;i<=m;i++)cin>>b[i];
			if(b[1]==p){
				cout<<"Yes"<<endl;
				for(int i=1;i<n;i++)cout<<"1 ";
				cout<<endl;
			}
			else cout<<"No"<<endl;
		}
	}
	
	return 0;
}
