//12 pts

#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=260;

ll c,t,n,m,x,a[3*N],b[3*N];
ll al,all,alll,ar,arr,arrr;
bool ans,choose[N];

inline void print(ll l,ll r){
	
	if(ans) return;
	for(int i=l;i<=r;i++) if(a[i]!=b[i-l+1]) return;
	
	ans=true;
	cout<<"Yes\n";
	
	for(int i=n-m;i>=1;i--) cout<<(choose[i]==0?2:1)<<' ';
	cout<<'\n';
	
	return;
}

inline void dfs(ll ct,ll l,ll r){
	
	if(ct==0) return (void)(print(l,r));
	
	ll al=a[l],ar=a[r],all=a[l+1],arr=a[r-1],alll=a[l-1],arrr=a[r+1];
	
	a[r+1]=al^all;
	choose[ct]=1;
	dfs(ct-1,l+2,r+1);
	a[r+1]=arrr;
	
	a[l-1]=ar^arr;
	choose[ct]=0;
	dfs(ct-1,l-1,r-2);
	a[l-1]=alll;
	
	return;
}

inline void solve1(){
	
	ans=false;
	dfs(n-m,n+1,n+n);
	
	if(!ans) cout<<"No\n";
	
	for(int i=n+1;i<=n+n;i++) a[i]=0;
	for(int i=1;i<=m;i++) b[i]=0;
	
	return;
}

inline void solve2(){
	
	ll ans=0;
	for(int i=1;i<=n;i++) ans^=a[i+n];
	
	if(ans==b[1]){
		
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<"1 ";
		cout<<'\n';
	}
	else cout<<"No\n";
	
	return;
}

int main(){
	
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	
	cin>>c>>t;
	while(t--){
		
		cin>>n>>m;
		
		for(int i=1;i<=n;i++) cin>>a[i+n];
		for(int i=1;i<=m;i++) cin>>b[i];
		
		if(c>=0&&c<=2) solve1();
		else if(c==3) solve2();
		else cout<<"This is too hard meaw QAQ\n";
	}
	
	return 0;
}

/*

This is too difficult...
I can only get [50,62] point...
All in all,It hasn't been ended yet,isn't it(?
We all have chances...
Meaw~~~
Nice to meet you~~~
luogu:¿¨ÅÁÍß_KAPawa 1271334
QQ:1706872443

*/
