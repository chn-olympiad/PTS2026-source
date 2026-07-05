#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,T,n,m,a[N],b[N],q[N],l,r;
string check(string s){
	l=20,r=19;
	for(int i=1;i<=n;i++) q[++r]=a[i];
	for(int i=0;i<s.size();i++){
		if(s[i]=='1'){
			int x=q[l],y=q[l+1];q[++r]=x^y,l+=2;
		}else{
			int x=q[r],y=q[r-1];q[--l]=x^y,r-=2;
		}
	}
	for(int i=l,j=1;i<=r;i++,j++)if(q[i]!=b[j]) return "";
	return s;
}
string dfs(string s,int p){
	if(p==n-m) return check(s);
	string g=dfs(s+'1',p+1),h=dfs(s+'2',p+1);
	if(g!="") return g;return h;
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(n==m){
		for(int i=1;i<=n;i++)if(a[i]!=b[i]){cout<<"No\n";return;}
		cout<<"Yes\n\n";return;
	}
	if(m==1){
		int y=0;
		for(int i=1;i<=n;i++) y^=a[i];
		if(y!=b[1]) cout<<"No\n";
		else{cout<<"Yes\n";for(int i=1;i<n;i++) cout<<"1 ";cout<<'\n';}
		return;
	}if(c<=2){
		string x=dfs("",0);
		if(x=="") cout<<"No\n";
		else{cout<<"Yes\n";for(int i=0;i<x.size();i++) cout<<(x[i]=='1'?1:2)<<' ';cout<<'\n';}
		return;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--) solve(); 
	return 0;
}
