#include <bits/stdc++.h>
using namespace std;
int n,k;
string s;
queue<string> q;
int check(string u,int m){
	int cnt=0;
	for(int l=0;l<m;l++){
		for(int r=l;r<m;r++){
			string ss="";
			for(int i=l;i<=r;i++){
				ss+=u[i];
			}
			if(ss<s){
				cnt++;
			}
		}
	}
	return cnt;
}
void solve(){
	cin>>n>>k;
	cin>>s;
	q.push(s);
	if(s=="0"){
		cout<<"Impossible\n";
		return;
	} 
	while(!q.empty()){
		string u=q.front(); 
		q.pop();
		int kkk=u.size();
		if(kkk > 15){
			cout<<"Impossible\n";
			return;
		}
		if(check(u,kkk)==k){
			cout<<u<<"\n";
			return;
		}
		q.push(u+"0");
		q.push(u+"1");
		q.push("0"+u);
		q.push("1"+u);
	}
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		solve();
		while(!q.empty()){
			q.pop();
		}
	}
	return 0;
} 
