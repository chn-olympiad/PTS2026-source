#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int a[N],b[N];
deque<int> q;
int n,m,step;
int f[N];
deque<int> qu;
bool fun(){
	for(int i=1;i<=m;i++){
		if(qu.front()!=b[i]){
			return 0;
		}
		qu.pop_front();
	}
	return 1;
}
bool check(){
	while(qu.size()){
		qu.pop_front();
	}
	for(int i=1;i<=n;i++){
		int x=q.front();
		q.pop_front();
		qu.push_back(x);
		q.push_back(x);
	}
	for(int i=1;i<=n-m;i++){
		if(f[i]==1){
			int x=qu.front();
			qu.pop_front();
			int y=qu.front();
			qu.pop_front();
			qu.push_back(x^y);
		}
		else{
			int x=qu.back();
			qu.pop_back();
			int y=qu.back();
			qu.pop_back();
			qu.push_front(x^y);
		}
	}
	return fun();
}
void solve(){
	int n,m;
	string s="2 2 1";
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	if((m-n)%3!=0||(n-3)%4!=0){
		cout<<"NO\n";
	}
	else{
		cout<<"YES\n";
		for(int i=1;i<=(m-3)/3;i++){
			cout<<s;
		}
		cout<<'\n';
	}
} 
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout); 
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,T;
	cin>>c>>T;
	while(T--){
		while(!q.empty()){
			q.pop_front();
		}
		if(c>=7&&c<=11){
			solve();
			continue;
		}
		cin>>n>>m;
		if(c==3){
			int cnt=0;
			for(int i=1;i<=n;i++){
				int k;
				cin>>k;
				cnt^=k;
			}
			int w;
			cin>>w;
			if(w==cnt){
				cout<<"YES\n";
				for(int i=1;i<n;i++){
					cout<<1<<" ";
				}
				cout<<'\n';
				continue;
			}
			else{
				cout<<"NO\n";
				continue;
			}
		}
		for(int i=1;i<=n;i++){
			cin>>a[i];
			q.push_back(a[i]);
		}
		int flag=0;
		for(int j=1;j<=m;j++){
			cin>>b[j];
			if(n!=m||b[j]!=a[j]){
				flag=1;
			}
		}
		if(!flag){
			cout<<"YES"<<'\n'<<'\n';
			continue;
		}
		flag=0;
		for(int i=0;i<=(1<<(n-m+1)-1);i++){
			int k=i;
			for(int j=1;j<=n-m;j++){
				f[j]=k%2;
				f[j]++;
				k/=2;
			}
			if(check()){
				flag=1;
				cout<<"YES\n";
				for(int j=1;j<=n-m;j++){
					cout<<f[j]<<" ";
				}
				cout<<'\n';
				break;
			}
		}
		if(!flag){
			cout<<"NO\n";
		}
	}
	return 0;
}
