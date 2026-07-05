#include<bits/stdc++.h>
#define int long long
#define rep(i,a,n) for(int i=a; i<=n; i++)
#define dop(i,a,n) for(int i=n; i>=a; i--)
#define fast cin.tie(0),cout.tie(0),ios::sync_with_stdio(0)
#define fre(k) freopen(k".in","r",stdin),freopen(k".out","w",stdout)
using namespace std;
const int N=25;
int c,t,n,k;
string s,f,t2;
void dfs(string t,int x,int l){
	if(x==l){
		int res=0,fl=0;
		rep(i,0,l-1){
			t2="";
			rep(j,i,i+n-1) t2+=t[j];
			if(t2==s){
				fl=1;
				break;
			}
		}
		if(!fl) return;
		rep(i,0,l-1)rep(len,1,l-i){
			t2="";
			rep(j,i,i+len-1) t2+=t[j];
		//	cout<<"dd:"<<t2<<"\n";
			if(t2<s) res++;
		}
		if(res==k) f=t;
		return;
	}
	dfs(t+"0",x+1,l);
	if(f!="") return;
	dfs(t+"1",x+1,l);
	if(f!="") return;
} 
signed main(){
	fre("string");
	fast;
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		f="";
		if(k-((n+1)*n/2-1)<0){
			cout<<"Impossible\n"; 
			continue;
		}
		rep(i,n,15){
			dfs("0",1,i);
			if(f!=""){
				cout<<f<<"\n";
				break;
			}
			dfs("1",1,i);
			if(f!=""){
				cout<<f<<"\n";
				break;
			}
		}
		if(f=="") cout<<"Impossible\n"; 
	}
	return 0;
}

