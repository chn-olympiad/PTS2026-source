//记得检查空间，linux编译，多测清空
#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=260;
int n,m,a[N],b[N];
deque<int> q;
bool check(int s){
	while(!q.empty())q.pop_front();
	for(int i=1;i<=n;i++)q.push_back(a[i]);
	for(int i=0;i<n-m;i++){
		int op=((s>>i)&1)+1;
		if(op==1){
			int x=q.front();q.pop_front();
			int y=q.front();q.pop_front();
			q.push_back(x^y);
		}else{
			int x=q.back();q.pop_back();
			int y=q.back();q.pop_back();
			q.push_front(x^y);
			
		}
	}
	for(int i=1;i<=m;i++){
		int x=q.front();q.pop_front();
		if(x!=b[i])return false;
	}
	return true;
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(n==m){
		bool flag=true;
		for(int i=1;i<=n;i++)flag&=a[i]==b[i];
		if(flag){
			cout<<"Yes\n\n";
		}else cout<<"No\n";
		return;
	}
	if(m==1){
		int res=0;
		for(int i=1;i<=n;i++)res^=a[i];
		if(res!=b[1]){
			cout<<"No\n";
		}else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<"1 ";
			cout<<endl;
		}
		return;
	}
	int K=(1<<(n-m))-1;
	for(int s=0;s<=K;s++){
		if(check(s)){
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++)cout<<((s>>i)&1)+1<<" ";
			cout<<endl;
			return;
		}
	}
	cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int cid,T;cin>>cid>>T;
	while(T--)solve();
}

