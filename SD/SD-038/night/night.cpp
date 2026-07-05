#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ve vector
#define pb push_back
#define p_q priority_queue
#define fi first
#define se second
#define lowbit ((x)&(-(x)))
using namespace std;
namespace cute_fzj_kuai_ruarua{
	int cid,T;
	int n,m,a[555],b[555];
	deque<int>q;
	void main(){
		cin>>cid>>T;
		while(T--){
			cin>>n>>m;
			for(int i=1;i<=n;i++) cin>>a[i];
			for(int i=1;i<=m;i++) cin>>b[i];
			if(n==m){
				bool f=0;
				for(int i=1;i<=n;i++) if(a[i]!=b[i]) f=1;
				if(f) cout<<"No\n";
				else cout<<"Yes\n";
				continue;
			}
			int sum=0;
			for(int i=1;i<=n;i++){
				sum^=a[i];
			}
			if(m==1){
				if(sum==b[1]){
					cout<<"Yes\n";
					for(int i=1;i<=n-m;i++) cout<<2<<" ";
					cout<<endl;
				}else cout<<"No\n";
				continue;
			}
			if(n-m<=16){
				bool f=0;
				for(int i=0;i<(1<<(n-m));i++){
					while(q.size()) q.pop_back();
					for(int j=1;j<=n;j++){
						q.push_back(a[j]);
					}
					for(int j=0;j<n-m;j++){
						if((i>>j)&1){
							int x=q.front();
							q.pop_front();
							x^=q.front();
							q.pop_front();
							q.push_back(x);
						}else{
							int x=q.back();
							q.pop_back();
							x^=q.back();
							q.pop_back();
							q.push_front(x);
						}
					}
					bool _=1;
					for(int j=1;j<=m;j++){
						if(q.front()!=b[j]){
							_=0;
							break;
						}
						q.pop_front();
					}
					if(_){
						cout<<"Yes\n";
						for(int j=0;j<n-m;j++){
							if((i>>j)&1) cout<<"1 ";
							else cout<<"2 ";
						}
						cout<<endl;
						f=1;
						break;
					}
				}
				if(!f) cout<<"No\n";
				continue;
			}
			cout<<"No\n";
		}
	}
}
using namespace cute_fzj_kuai_ruarua;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cute_fzj_kuai_ruarua::main();
	return 0;
}
