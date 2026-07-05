#include<bits/stdc++.h>

using namespace std;

ifstream fin("night.in");
ofstream fout("night.out");
#define cin fin
#define cout fout
#define endl '\n'

const int N=3e2+9;

int a[N],b[N],n,m;

deque<int> q;
vector<int> opr;
inline bool DFS(int i){
	if(i==n-m){
		if(vector<int>(q.begin(),q.end())==vector<int>(b+1,b+m+1)){
			cout<<"Yes"<<endl;
			for(int x:opr) cout<<x<<' ';cout<<endl;
			return 1;
		}
		return 0;
	}

	int x=q.front();q.pop_front();
	int y=q.front();q.pop_front();
	q.push_back(x^y),opr.push_back(1);
	if(DFS(i+1)) return 1;
	q.pop_back(),opr.pop_back();
	q.push_front(y),q.push_front(x);

	x=q.back();q.pop_back();
	y=q.back();q.pop_back();
	q.push_front(x^y),opr.push_back(2);
	if(DFS(i+1)) return 1;
	q.pop_front(),opr.pop_back();
	q.push_back(y),q.push_back(x);

	return 0;
}

inline void Solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];

	if(n-m<=20){
		opr.clear();
		q=deque<int>(a+1,a+n+1);
		if(!DFS(0)) cout<<"No"<<endl;
	}else if(m==1){
		int sum=0;
		for(int i=1;i<=n;i++) sum^=a[i];
		if(sum==b[1]){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++) cout<<1<<' ';cout<<endl;
		}else{
			cout<<"No"<<endl;
		}
	}
}

signed main(){
	int c,T;
	cin>>c>>T;
	while(T--) Solve();

	return 0;
}