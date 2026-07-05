#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define F first
#define S second
#define mkp make_pair
#define bug cout<<"---\n";
int c,T;
int n,m;
int a[10100],b[10100];
int ok(int res){
	deque<int>dq;
	for(int i=1;i<=n;i++){
		dq.push_back(a[i]);
	}
	for(int i=1;i<=n-m;i++){
		if((res&(1<<(i-1)))){
			int x=dq.front();dq.pop_front();
			int y=dq.front();dq.pop_front();
			dq.push_back(x^y);
		}else{
			int x=dq.back();dq.pop_back();
			int y=dq.back();dq.pop_back();
			dq.push_front(x^y);
		}
	}
	for(int i=1;i<=m;i++){
		int x=dq.front();dq.pop_front();
		if(x!=b[i]) return 0;
	}return 1;
}
int Tcnt;
signed main(){
//	ios::sync_with_stdio(0);cin.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}for(int j=1;j<=m;j++){
			cin>>b[j];
		}
		if(n==m){
			int flag=0;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]) flag=1;
			}if(flag) cout<<"No\n";
			else cout<<"Yes\n\n";
			continue;
		}
		if(c<=2&&c){
			int Sit=(1<<(n-m)),flag=0,ans;
			for(int res=0;res<Sit;res++){
				if(ok(res)){
					flag=1;
					ans=res;
					break;
				}
			}
			if(flag==0) cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					if((ans&(1<<(i-1)))) cout<<"1 ";
					else cout<<"2 ";
				}cout<<"\n";
			}
		}else if(m==1){
			int sum=0;
			for(int i=1;i<=n;i++) sum=sum^a[i];
			if(sum!=b[1]) {
				cout<<"No\n";
			}else{
				cout<<"Yes\n";
				for(int i=1;i<=n-1;i++) cout<<"1 ";
				cout<<"\n";
			}
		}else/* if(c>=7&&c<=11)*/{
			Tcnt++;
			
			int sum=0;
			for(int i=n;i>m;i--){
				sum=sum^a[i];
			}
			if(sum!=0||(n-m)%3!=0) cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=1;i<=(n-m)/3;i++) cout<<"2 1 2 ";
				cout<<"\n";
			}
		}
	}


	return 0;
}

