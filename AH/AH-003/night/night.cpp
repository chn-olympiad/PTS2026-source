#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pb push_back
#define fi first
#define se second
#define mkp make_pair
#define pii pair<int,int>
#define chkmax(a,b) a=max(a,b)
#define chkmin(a,b) a=min(a,b)
using namespace std;
int Testid,T;
const int N=255;
int n,m,w;
int a[N],b[N];
int op[N];
deque<int> seq;
set<int> s;
bool check(){
	seq.clear(); seq.shrink_to_fit();
	for(int i=1;i<=n;i++)seq.pb(a[i]);
	for(int i=1;i<=w;i++){
		if(op[i]==1){
			int x=seq.front();
			seq.pop_front();
			int y=seq.front();
			seq.pop_front();
			seq.pb(x^y);
		}
		else{
			int x=seq.back();
			seq.pop_back();
			int y=seq.back();
			seq.pop_back();
			seq.push_front(x^y);
		}
	}
	for(int i=1;i<=m;i++){
		int x=seq.front();
		seq.pop_front();
		if(b[i]!=x)return 0;
	}
	return 1;
}
void solveA(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	w=n-m;
	for(int s=0;s<(1<<w);s++){
		for(int i=1;i<=w;i++){
			if(s>>(i-1)&1)op[i]=2;
			else op[i]=1;
		}
		if(check()){
			cout<<"Yes\n";
			for(int i=1;i<=w;i++)cout<<op[i]<<' ';
			cout<<'\n';
			return ;
		}
	}
	cout<<"No\n";
	return ;
}
void solveB(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	int sum=0;
	for(int i=1;i<=n;i++)sum^=a[i];
	w=n-m;
	if(sum==b[1]){
		cout<<"Yes\n";
		for(int i=1;i<=w;i++)cout<<"1 ";
		cout<<endl;
	}
	else cout<<"No\n";
	return ;
}
void solvePianfen(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	for(int i=0;i<30;i++){
		int ca=0,cb=0;
		for(int j=1;j<=n;j++)if(a[j]>>i&1)ca++;
		for(int j=1;j<=m;j++)if(b[j]>>i&1)cb++;
		if(ca< cb){
			cout<<"No\n";
			return ;
		}
	}
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++)cout<<"1 ";
	cout<<endl;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>Testid>>T;
	if(Testid<=2)while(T--)solveA();
	if(Testid==3)while(T--)solveB();
	if(Testid> 3)while(T--)solvePianfen();
}
/*
0 1
7 2
7 5 4 5 6 5 3
5 6
*/
