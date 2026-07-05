#include <bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int s=0,fl=1;
	char p=getchar();
	while(p<'0'||p>'9'){
		if(p=='-') fl=-1;
		p=getchar();
	}
	while(p>='0'&&p<='9'){
		s*=10;
		s+=p-'0';
		p=getchar();
	}
	return s*fl;
}
int ans,n,m,s[105],c[105],a[105],b[105];
void dfs(int x){
	if(ans) return; 
	if(x==n-m+1){
		int l=n+1,r=n+n;
		for(int i=1;i<=n;++i) s[i+n]=a[i];
		for(int i=1;i<x;++i){
			if(c[i]==1){
				s[++r]=s[l]^s[l+1];
				l+=2;
			}
			else{
				s[--l]=s[r]^s[r-1];
				r-=2;
			}
		}
		int fl=1;
		for(int i=l;i<=r;++i){
			if(b[i-l+1]!=s[i]){
				fl=0;
				break ;
			}
		}
		if(fl==1){
			ans=1;
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;++i){
				cout<<c[i]<<' ';
			}
			cout<<'\n';
		}
		return ;
	}
	c[x]=1;
	dfs(x+1);
	if(ans) return ;
	c[x]=2;
	dfs(x+1);
	
}
inline void solve(){
	cin>>n>>m;
//	cout<<n<<' '<<m<<"QWQ"<<'\n';
	ans=0;
	for(int i=1;i<=n;++i) cin>>a[i];
	for(int i=1;i<=m;++i) cin>>b[i];
	dfs(1);
//	cout<<ans<<'\n';
	if(!ans) cout<<"No"<<'\n';
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,t=1;
	cin>>C>>t;
	while(t--){
		solve();
	}
}

