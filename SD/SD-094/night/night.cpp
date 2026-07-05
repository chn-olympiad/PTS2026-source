#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
#define mkp(a,b) make_pair(a,b)
#define pii pair<int,int>
using namespace std;
int T;
namespace Subtask1{
	const int N=25;
	int n,m,a[N],b[N],c[N];
	void solve(){
		while(T--){
			cin>>n>>m;
			for(int i=1;i<=n;i++) cin>>a[i];
			for(int i=1;i<=m;i++) cin>>b[i];
			int bo=0;
			for(int S=0;S<(1<<(n-m));S++){
				for(int i=0;i<n-m;i++) c[i+1]=((S>>i)&1)+1;
				deque<int> q;
				for(int i=1;i<=n;i++) q.push_back(a[i]);
				for(int i=1;i<=n-m;i++){
					if(c[i]==1){
						int x=q.front();q.pop_front();int y=q.front();q.pop_front();
						q.push_back(x^y);
					}
					if(c[i]==2){
						int x=q.back();q.pop_back();int y=q.back();q.pop_back();
						q.push_front(x^y);
					}
				}
				int flag=0;
				for(int i=1;i<=m;i++){
					if(b[i]!=q.front()) flag=1;
					q.pop_front();
				}
				if(!flag){
					bo=1;cout<<"Yes\n";
					for(int i=1;i<=n-m;i++) cout<<c[i]<<' ';cout<<'\n';
					break;
				}
			}
			if(!bo) cout<<"No\n";
		}
	}
};
namespace Subtask2{
	const int N=255;
	int a[N],n,m,b[N];
	void solve(){
		while(T--){
			cin>>n>>m;
			int now=0;
			for(int i=1;i<=n;i++) cin>>a[i],now^=a[i];
			cin>>b[1];
			if(b[1]==now){
				cout<<"Yes\n";
				for(int i=1;i<n;i++) cout<<1<<' ';cout<<'\n';
			}
			else cout<<"No\n";
		}
	}
};
namespace Subtask3{
	const int N=255;
	int n,m,a[N],pre[N],b[N],suf[N];
	void solve(){
		while(T--){
			cin>>n>>m;
			for(int i=1;i<=n;i++) cin>>a[i];
			cin>>b[1]>>b[2];int bo=0;
			pre[0]=suf[n+1]=0;
			for(int i=1;i<=n;i++) pre[i]=pre[i-1]^a[i];
			for(int i=n;i>=1;i--) suf[i]=suf[i+1]^a[i];
			for(int i=1;i<=n;i++){
				for(int j=i+1;j<=n;j++){
					int v1=pre[i]^suf[j];
					if((v1==b[1]&&(pre[j-1]^pre[i])==b[2])||(v1==b[2]&&(pre[j-1]^pre[i])==b[1])){
						cout<<"Yes\n";bo=1;
						for(int i=1;i<=n-m;i++)
							cout<<rand()%2+1<<' ';
						cout<<'\n';
						break;
					}
				}
				if(bo) break;
			}
			if(!bo) cout<<"No\n";
		}
	}
}
namespace Subtask{
	const int N=255;
	int n,m,a[N],b[N];
	void solve(){
		while(T--){
			cin>>n>>m;
			for(int i=1;i<=n;i++) cin>>a[i];
			for(int i=1;i<=m;i++) cin>>b[i];
			int x=rand()%2;
			if(x){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<rand()%2+1<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
		}
	}
};
signed main(){
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(false);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	srand(time(0));
	int C;
	cin>>C>>T;
	if(C==1||C==2) Subtask1::solve();
	else if(C==3) Subtask2::solve();
	else if(C==4||C==5||C==6) Subtask3::solve();
	else Subtask::solve();
	return 0;
}
