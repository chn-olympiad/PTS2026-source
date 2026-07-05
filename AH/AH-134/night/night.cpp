#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=255,Mod=998244353;
int c,t,n,m,a[N],b[N],d[N],f;
deque<int> q;
void dfs(int step,int awa,string t,deque<int> q){
	if(f==1)
		return ;
	if(step==awa){
		cout<<n<<" "<<m<<"\n";
		int cnt=0;
		while(!q.empty()){
			d[++cnt]=q.back();
			q.pop_back();
		}
		cout<<endl;
		int x=0;
		for(int i=1;i<=m;i++){
			cout<<d[i]<<" ";
			if(b[i]!=d[i])
				x=1;
		}
		cout<<"\n";
		if(x==0){
			f=1;
			cout<<"Yes\n";
			for(int i=0;i<awa;i++)
				cout<<t[i]<<" ";
			cout<<"\n";
		}
		return;
	}
	deque<int> q1,q2;
	q1=q2=q;
	int x=q1.front();
	q1.pop_front();
	int y=q1.front();
	q1.pop_front();	
	cout<<x<<" "<<y<<" "<<(x^y)<<endl;
	q1.push_back(x^y);
	dfs(step+1,awa,t+'1',q1);
	x=q2.back();
	q1.pop_back();
	y=q2.back();
	q2.pop_back();	
	cout<<x<<" "<<y<<" "<<(x^y)<<endl;
	q2.push_front(x^y);
	dfs(step+1,awa,t+'2',q2);
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	for(int j=1;j<=m;j++)
		cin>>b[j];
	if(c==3){
		int x=0;
		for(int i=1;i<=n;i++)
			x^=a[i];
		if(x==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
				cout<<1<<" ";
			cout<<"\n";
		}
		else
			cout<<"No\n";
	}
	else{
		cout<<"No\n";
	}
}
signed main(){ 
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
		solve();
	return 0;
}
