#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
#define up(_i,_l,_r) for(auto _i=_l;_i<=_r;_i++)

using namespace std;
const int N=255;
int n,m,a[N],b[N];
deque<int> q;
bool ok=0;
void dfs(string s){
//	cout<<q.size()<<endl;
	if(ok) return;
	if(q.size()==m){
		deque<int> tmp=q;int cnt=0;
		while(!tmp.empty()){
			int f=tmp.front();tmp.pop_front();
			if(f!=b[++cnt]) return;
		}
		ok=1;
		cout<<"Yes"<<endl;
		up(i,0,n-m-1) cout<<s[i]<<' ';
		cout<<endl;
		return;
	}
	int f1=q.front(),b1=q.back();
	q.pop_front();q.pop_back();
	if(q.empty()){
//		cout<<"hello"<<endl;
		q.push_back(f1^b1);
		dfs(s+"1");
		q.pop_back();
	}else{
		int f2=q.front(),b2=q.back();
		q.push_back(b1);q.push_back(f1^f2);
		q.pop_front();
		dfs(s+"1");
		q.push_front(f2);
		q.pop_back();q.pop_back();
		
		q.push_front(f1);q.push_front(b1^b2);
		q.pop_back();
		dfs(s+"2");
		q.push_back(b2);
		q.pop_front();q.pop_front();
	}
	q.push_front(f1);q.push_back(b1);
}
/*

*/
void solve(){
	q.clear();
	ok=0;
	cin>>n>>m;
	up(i,1,n){
		cin>>a[i];
		q.push_back(a[i]);
	}
	up(i,1,m) cin>>b[i];
	if(n<=20){
		dfs("");
		if(!ok) cout<<"No"<<endl;
	}else{
		int sum1=0,sum2=0;
		up(i,1,n) sum1^=a[i];
		up(i,1,m) sum2^=b[i];
		if(sum1==sum2){
			cout<<"Yes"<<endl;
			up(i,1,n-m) cout<<1<<' ';
			cout<<endl;
		}else cout<<"No"<<endl;
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		solve();
	}
	return 0;
}

