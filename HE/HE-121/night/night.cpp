#include<bits/stdc++.h>
#define int long long
using namespace std;

map<int,int> a,b;
int n,m;

inline bool check(int l){
	for(int i=1;i<=m;i++){
		if(b[i]!=a[l+i-1])return false;
	}
	return true;
}

bool flag;

inline void dfs(int l,int r,string ans){
	if(r-l+1<m||flag)return;
	if(check(l)){
		flag=true;
		puts("Yes");
		cout<<ans<<endl;
	}
	int cnt=a[r+1];
	a[r+1]=a[l]^a[l+1];
	string c=ans;
	if(ans!="")c+=" ";
	c+="1";
	dfs(l+2,r+1,c);
	a[r+1]=cnt;
	cnt=a[l-1];
	a[l-1]=a[r]^a[r-1];
	c=ans;
	if(ans!="")c+=" ";
	c+="2"; 
	dfs(l-1,r-2,c);
	a[l-1]=cnt;
}

inline void solve(){
	a.clear();
	b.clear();
	cin>>n>>m;
	flag=false;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	dfs(1,n,"");
	if(!flag){
		puts("No");
	}
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	cin.tie();
	cout.tie();
	int c,t;
	cin>>c>>t;
	while(t--)solve();
	
	return 0;
} 
