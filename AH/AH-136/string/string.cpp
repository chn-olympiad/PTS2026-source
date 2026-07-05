#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;
namespace sol1{
	string nans="";
	bool check(string t){
		if(t.find(s)==string::npos) return 0;
		int ans=0;
		for(int i=0;i<t.size();i++){
			for(int j=1;i+j<=t.size();j++){
				ans+=t.substr(i,j)<s;
			}
		}
		return ans==k;
	}
	void dfs(int k,int n,string t=""){
		if(k==n){
			if(check(t)) nans=t;
			return;
		}
		dfs(k+1,n,t+"1"); dfs(k+1,n,t+"0");
	}
	void solve(){
		while(t--){
			cin>>n>>k>>s;
			nans="";
			for(int i=1;i<=15;i++){
				dfs(0,i); if(nans!="") break;
			}
			if(nans=="") nans="Impossible";
			cout<<nans<<'\n';
		}
	}
}
namespace sol2{
	string f[2005];
	int w[2005];
	void solve(){
		while(t--){
			cin>>n>>k>>s;
			if(n==1){
				cout<<"Imposssible\n"; continue; 
			}
			for(int i=1;i<=2000;i++) f[i]=""; 
			int mx=0;
			for(int i=1;;i++){
				w[i]=i*(i+1)/2-(i>=n?(i-n+1)*(i-n+2)/2:0);
				if(w[i]>2000) break;
				mx=i;
			}
			for(int i=n;i<=mx;i++){
				f[w[i]]=string(i,'0');
			}
			for(int i=1;i<k;i++){
				if(f[i]=="") continue;
				for(int j=1;j<=mx;j++){
					string nw=f[i]+"1"+string(j,'0');
					if(i+w[j]>k) continue;
					if(f[i+w[j]]==""||f[i+w[j]].size()>nw.size()||(f[i+w[j]].size()==nw.size()&&f[i+w[j]]>nw)){
						f[i+w[j]]=nw;
					}
				}
			}
			if(f[k]=="") cout<<"Impossible\n";
			else cout<<f[k]<<'\n';
		}
	}
}
namespace sol3{
	void solve(){

	}
}
int main(){
	freopen("string.in","r",stdin); freopen("string.out","w",stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	cin>>c>>t;
	if(c<=3) sol1::solve();
	else if(c<=6) sol2::solve();
	else if(c<=9) sol3::solve();
	return 0;
}