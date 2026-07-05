#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=250+10;
int c,T,n,m,ch[N],ans[N],f;
deque<int>a,b,aa;
void dfs(int x){
	if(f) return ;
	if(x>n-m){
		aa.clear();
		for(auto x:a){
			aa.push_back(x);
		}
		for(int i=1;i<=n-m;i++){
			if(ch[i]==1){
				int p=aa.front();
				aa.pop_front();
				int q=aa.front();
				aa.pop_front();
				aa.push_back(p^q);
			}
			else{
				int p=aa.back();
				aa.pop_back();
				int q=aa.back();
				aa.pop_back();
				aa.push_front(p^q);
			}
		}
		if(b==aa){
			f=1;
			memcpy(ans,ch,sizeof(ans));
		}
		return ;
	}
	ch[x]=1;
	dfs(x+1);
	ch[x]=2;
	dfs(x+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		int yha=0,yhb=0;
		f=0;
		a.clear(),b.clear();
		cin>>n>>m;
		for(int i=1,x;i<=n;i++){
			cin>>x;
			a.push_back(x);
			yha^=x;
		}
		for(int i=1,x;i<=m;i++){
			cin>>x;
			b.push_back(x);
			yhb^=x;
		}
		if(a==b){
			cout<<"Yes\n\n";
			continue;
		}
		if(m==1){
			if(yha==yhb){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					cout<<1<<" ";
				}
				cout<<"\n";
			}
			else{
				cout<<"No\n";
			}
			continue;
		}
		if(yha!=yhb){
			cout<<"No\n";
			continue;
		}
		if(n-m>25){
			cout<<"No\n";
		}
		dfs(1);
		if(f){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<ans[i]<<" ";
			}
			cout<<"\n";
		}
		else{
			cout<<"No\n";
		}
	}
	return 0;
}
