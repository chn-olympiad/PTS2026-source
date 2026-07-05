#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=260;
#define endl '\n'
#define fi first
#define se second
int a[N],b[N];
int n,m;
string bfs(){
	queue< pair<string,string> > q;
	string a1="",b1="";
	for(int i=1;i<=n;i++) a1+=(char)(a[i]+'0');
	for(int i=1;i<=m;i++) b1+=(char)(b[i]+'0');
	q.push({a1,""});
	while(!q.empty()){
		auto t=q.front();q.pop();
		if((int)t.fi.size()<(int)b1.size()) continue;
		if(t.fi==b1) return t.se;
		pair<string,string> t1,t2;
		int yh1=(int)(t.fi[1]-'0')^(int)(t.fi[0]-'0');
		int yh2=(int)(t.fi[(int)t.fi.size()-1]-'0')^(int)(t.fi[(int)t.fi.size()-2]-'0');
		t1.fi=t.fi.substr(2)+(char)(yh1+'0');t1.se=t.se+'1';
		t2.fi=(char)(yh2+'0')+t.fi.substr(0,(int)t.fi.size()-2);t2.se=t.se+'2';
		q.push(t1);q.push(t2);
	}
	return "0";
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(m==1){
			int ans=0;
			for(int i=1;i<=n;i++) ans=ans^a[i];
			if(ans==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++) cout<<1<<' ';
				cout<<'\n';
			}else cout<<"No\n";
		}else if(n==m){
			bool ko=true;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					ko=false;break;
				}
			}
			if(ko) cout<<"Yes\n\n";
			else cout<<"No\n";
		}else{
			string ans=bfs();
			if(ans=="0") cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=0;i<(int)ans.size();i++){
					cout<<ans[i]<<' ';
				}
				cout<<'\n';
			}
		}
	}
	return 0;
}