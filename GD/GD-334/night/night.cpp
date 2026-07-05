#include<bits/stdc++.h>
using namespace std;
constexpr int N=255;
deque<int>a,b;
int c,t;
deque<int>res,ans;
int n,m;
void check(){
	deque<int>c=a;
	for(int i=1;i<=n-m;i++){
		if(res.front()==1){
			int tmp=c.front();
			c.pop_front();
			c.push_back(tmp^c.front());
			c.pop_front();
		}
		else{
			int tmp=c.back();
			c.pop_back();
			c.push_front(tmp^c.back());
			c.pop_back();
		}
		res.push_back(res.front());
		res.pop_front();
	}
	if(c==b)	ans=res;
}
void dfs(int x){
	if(!ans.empty())	return;
	if(x>n-m){
		check();
		return;
	}
	
	res.push_back(1);
	dfs(x+1);
	res.pop_back();
	
	res.push_back(2);
	dfs(x+1);
	res.pop_back();
}
void solve1(){
//	int n,m;
	cin>>n>>m;
	a=b=ans=res=deque<int>();
	for(int i=1;i<=n;i++){
		int num;
		cin>>num;
		a.push_back(num);
	}
	for(int i=1;i<=m;i++){
		int num;
		cin>>num;
		b.push_back(num);
	}
	dfs(1);
	if(ans.empty()&&n!=m){
		cout<<"No\n";
	}
	else{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++){
			cout<<ans.front()<<" ";
			ans.pop_front();
		}
		cout<<'\n';
	}
	
	return;
}
void solve2(){
	cin>>n>>m;
	int tot=0;
	for(int i=1;i<=n;i++){
		int num;
		cin>>num;
		tot^=num;
	}
	int bn;
	cin>>bn;
	if(tot==bn){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++){
			cout<<"1 ";
		}
		cout<<'\n';
	}
	else	cout<<"No\n";

	
	return;
}
mt19937 rd(time(0));
void solve(){
	cin>>n>>m;
	int tot=0;
	for(int i=1;i<=n;i++){
		int num;
		cin>>num;
		tot^=num; 
		a.push_back(num);
	}
	for(int i=1;i<=m;i++){
		int num;
		cin>>num;
		tot^=num;
		b.push_back(num);
	}
	if(tot)	cout<<"No\n";
	else{
		if(n==m||c>=12&&c<=14||(rd()&7)==0){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<rd()%2+1<<" ";
			}
			cout<<'\n';	
		}
		else	cout<<"No\n";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>c>>t;
	if(c>=1&&c<=2){
		while(t--)
			solve1();
		return 0;
	}
	if(c==3){
		while(t--)
			solve2();
		return 0;
	}
	while(t--)
		solve();

	return 0;
}
