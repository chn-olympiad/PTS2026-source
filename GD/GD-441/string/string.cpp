#include<bits/stdc++.h>
using namespace std;	
int n,k,op=0;
string s;
void dfs(int t,string p,int g){
	if(op) return;
	if(t==g+1){
		int f=p.find(s);
		if(f<0||f>=p.size()) return;
		int sp=0;
		for(int i=0;i<p.size();i++){
			for(int j=0;j<n&&i+j<p.size();j++){
				if(p[i+j]<s[j]){
					sp+=p.size()-i-j;
					break;
				}
				else if(p[i+j]>s[j]){
					break;
				}
				else if(j!=n-1) sp++;
			}
			if(sp>k) return;
		}
		if(sp==k){
			cout<<p<<endl;
			op=1;
			return;
		}
		return;
	} 
	dfs(t+1,p+"0",g);
	dfs(t+1,p+"1",g);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		op=0;
		for(int i=n;i<=15;i++){
			dfs(0,"",i-1);
			if(op) break;
		}
		if(!op) cout<<"Impossible"<<endl;
	}
	
	return 0;
}
