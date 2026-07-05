#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
using namespace std;
typedef long long ll;
#define cin slkdfjs
#define cout lksjfds
ifstream cin("night.in");
ofstream cout("night.out");
const int MAXN=250+5;
int tc,T;
int n,m,a[MAXN],b[MAXN];
namespace Baoli1{
	deque<int>dq;
	int ans;
	bool cz;
	int lst[MAXN];
	void dfs(int u){
		if(cz){
			return;
		}
		if(u==n-m+1){
			int id=0;
			bool gd=true;
			for(auto v:dq){
				++id;
				if(v!=b[id]){
					gd=false;
					break;
				}
			}
			if(!gd){
				return;
			}
			cz=true;
			cout<<"Yes\n";
			rep(i,1,n-m){
				cout<<lst[i]<<" ";
			}
			cout<<"\n";
			return;
		}
		lst[u]=1;
		int fst=dq.front();
		dq.pop_front();
		int sec=dq.front();
		dq.pop_front();
		dq.push_back(fst^sec);
		dfs(u+1);
		if(cz){
			return;
		}
		dq.pop_back();
		dq.push_front(sec);
		dq.push_front(fst);
		lst[u]=2;
		fst=dq.back();
		dq.pop_back();
		sec=dq.back();
		dq.pop_back();
		dq.push_front(fst^sec);
		dfs(u+1);
		dq.pop_front();
		dq.push_back(sec);
		dq.push_back(fst);
	}
	void Do(){
		dq.clear();
		rep(i,1,n){
			dq.push_back(a[i]);
		}
		ans=0;
		cz=false;
		dfs(1);
		if(!cz){
			cout<<"No\n";
		}
	}
}
void Do(int tt){
	cin>>n>>m;
	rep(i,1,n){
		cin>>a[i];
	}
	rep(i,1,m){
		cin>>b[i];
	}
	// if(tt!=33){
	// 	return;
	// }
	// cout<<n<<" "<<m<<"\n";
	// rep(i,1,n){
	// 	cout<<a[i]<<" \n"[i==n];
	// }
	// rep(i,1,m){
	// 	cout<<b[i]<<" \n"[i==m];
	// }
	if(m==1){
		int num=0;
		rep(i,1,n){
			num^=a[i];
		}
		if(num==b[1]){
			cout<<"Yes\n";
			rep(i,1,n-m){
				cout<<1<<" ";
			}
			cout<<"\n";
		}else{
			cout<<"No\n";
		}
		return;
	}else if(tc<=2){
		Baoli1::Do();
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>tc>>T;
	rep(i,1,T){
		Do(i);
	}
	return 0;
}