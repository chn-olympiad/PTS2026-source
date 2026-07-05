#include<bits/stdc++.h>
using namespace std;
using ll=long long;
namespace Elaina{
	string s,ans;
	int n,k;
	int dfs(string t,int mx){
		if(t.size()==mx){
			int l=0,e=0;
			for(int i=0;i<mx;i++){
				int st=0;
				for(int j=i;j<mx;j++){
					if(!st&&j-i<n){
						if(t[j]<s[j-i])st=-1;
						if(t[j]>s[j-i])st=1;
					}
					if(st==-1||(st==0&&j-i+1<n))l++;
					if(st==0&&j-i+1==n)e++;
				}
			}
			ans=t;
			return l==k&&e>0;
		}
		return dfs(t+'0',mx)||dfs(t+'1',mx);
	}
	void solve(int tc){
		cin>>n>>k>>s;
		bool fnd=0;
		for(int i=n;i<=15;i++){
			if(dfs("",i)){
				cout<<ans<<'\n';
				fnd=1;
				break;
			}
		}
		if(!fnd)cout<<"Impossible"<<'\n';
	}
	void main(){
		freopen("string.in","r",stdin);
		freopen("string.out","w",stdout);
		ios::sync_with_stdio(0);cin.tie(0);
		int tc,T;
		cin>>tc>>T;
		while(T--)solve(tc);
	}
}
int main(){
	Elaina::main();
}

