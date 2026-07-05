#include<bits/stdc++.h>
using namespace std;

int n,k;
string s;

bool dfs(int x,string st,int lim){
	if(x==lim+1){
		if(st.find(s)==string::npos)return false;
		int cnt=0;
		for(int i=0;i<lim;i++){
			string t="";
			for(int j=i;j<lim;j++){
				t+=st[j];
				if(t<s)cnt++;
				if(cnt>k)return false;
			}
		}
		if(cnt==k){
			cout<<st<<'\n';
			return true;
		}
		return false;
	}
	if(dfs(x+1,st+'0',lim))return true;
	if(dfs(x+1,st+'1',lim))return true;
	return false;
}

void Solve(){
	cin>>n>>k;
	cin>>s;
	for(int i=n;i<=15;i++){
		if(dfs(1,"",i))return;
	}
	cout<<"Impossible\n";
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		Solve();
	}
	return 0;
}