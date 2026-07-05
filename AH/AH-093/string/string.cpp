#include<bits/stdc++.h>
using namespace std;
int C,T,n,k;
string s;
bool f;
void dfs(int idx,int N,string t){
	if(f) return;
	if(idx>=N){
		bool f0=0;
		for(int l=0;l<N-n+1;l++){
			int r=l+n-1;
			string c;
			for(int i=l;i<=r;i++){
				c=c+t[i];
			}
			if(c==s){
				f0=1;
				break;
			}
		}
		if(f0){
			int cnt=0;
			for(int l=0;l<N;l++){
				for(int r=l;r<N;r++){
					string c;
					for(int i=l;i<=r;i++){
						c=c+t[i];
					}
					if(c<s) cnt++;
				}
			}
			if(cnt==k){
				cout<<t<<'\n';
				f=1;
			}
		}
		return;
	}
	t=t+'0';
	dfs(idx+1,N,t);
	t[t.size()-1]='1';
	dfs(idx+1,N,t);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>k>>s;
		f=0;
		for(int i=1;i<=15;i++){
			string t;
			dfs(0,i,t);
			if(f) break;
		}
		if(!f) cout<<"Impossible\n";
	}
	return 0;
}
