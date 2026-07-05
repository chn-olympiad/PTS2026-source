#include<bits/stdc++.h>
using namespace std;
const int N = 1000,dt = 300;
int c,t,n,m,a[N],b[N],st[N],len;

bool check(int d){
	for(int i=1;i<=m;i++)
		if(a[d+i]!=b[i]) return false;
	return true;
}
bool dfs(int l,int r){
	bool b;
	if(r-l+1==m){
		b = check(l-1);
		if(b){
			cout<<"Yes\n";
			for(int i=1;i<=len;i++) cout<<st[i]<<" ";
			cout<<"\n";
		}
		return b;
	}
	int t1,t2;
	//operation 1
	t1 = a[l],t2 = a[l+1];
	a[r+1] = t1^t2;
	st[++len] = 1;
	b = dfs(l+2,r+1);
	len--;
	a[l] = t1,a[l+1] = t2;
	if(b) return b;
	//operation 2
	t1 = a[r],t2 = a[r-1];
	a[l-1] = t1^t2;
	st[++len] = 2;
	b = dfs(l-1,r-2);
	len--;
	a[r] = t1,a[r-1] = t2;
	return b;
}
bool dfs2(int l,int r,int c1,int c2){
	bool b;
	if(r-l+1==m){
		b = check(l-1);
		if(b){
			cout<<"Yes\n";
			for(int i=1;i<=len;i++) cout<<st[i]<<" ";
			cout<<"\n";
		}
		return b;
	}
	int t1,t2;
	//operation 2
	if(c2<=(n-m)/3*2){
		t1 = a[r],t2 = a[r-1];
		a[l-1] = t1^t2;
		st[++len] = 2;
		b = dfs2(l-1,r-2,c1,c2+1);
		len--;
		a[r] = t1,a[r-1] = t2;
		if(b) return b;
	}
	//operation 1
	if(c2-2*c1>=2){
		t1 = a[l],t2 = a[l+1];
		a[r+1] = t1^t2;
		st[++len] = 1;
		b = dfs2(l+2,r+1,c1+1,c2);
		len--;
		a[l] = t1,a[l+1] = t2;
	}
	return b;
}
void solve(){
	len = 0;
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[dt+i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(m==1){
		int s = 0;
		for(int i=1;i<=n;i++) s^=a[dt+i];
		if(s==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++) cout<<"1 ";
			cout<<"\n";
		}
		else cout<<"No\n";
	}
	else if(7<=c && c<=11){
		if((n-m)%3!=0) cout<<"No\n";
		else if(!dfs2(dt+1,dt+n,0,0)) cout<<"No\n";
	}
	else{
		if(!dfs(dt+1,dt+n)) cout<<"No\n";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
