#include <bits/stdc++.h>
using namespace std;
//#define int long long
//const int N=;
#define endl '\n'
int n,k;
string s;
int pd(string o){
	int k1=0;
	for(int len=1;len<=(int)o.size();len++){
		for(int l=0;l+len<=(int)o.size();l++){
			string o1=o.substr(l,len);
			if(o1<s) k1++;
		}
	}
	return k1;
}
string bfs(){
	queue<string> q;
	q.push(s);
	if(s=="0") return "Impossible";
	while(!q.empty()){
	//	cout<<(int)q.size()<<'$'<<endl;
		string t=q.front();q.pop();
		//cout<<t<<"&";
		int ans=pd(t);
		//cout<<ans<<':'<<endl;
		if(ans>k){
		//	cout<<':'<<endl;
			continue;
		}
		else if(ans==k) return t;
		else{
			string t1='0'+t;q.push(t1);
			string t2='1'+t;q.push(t2);
			string t3=t+'0';q.push(t3);
			string t4=t+'1';q.push(t4);
		}
	}
	return "Impossible";
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;cin>>c>>t;
	if(c>=4&&c<=6){
		int cnt=0;
		for(int len=1;len<n;len++){
			for(int l=0;l+len<n;l++){
       			cnt++;
			}
		}
		if((k-cnt)%(n-1)==0){
			for(int i=1;i<=((k-cnt)/(n-1));i++){
				s+='0';
			}
			cout<<s<<endl;
		}else cout<<"Impossible"<<endl;
	}
	while(t--){
		cin>>n>>k>>s;
		string res=bfs();
		cout<<res<<endl;
	}
	return 0;
}