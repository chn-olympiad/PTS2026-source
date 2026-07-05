#include<bits/stdc++.h>
using namespace std;
#define int long long
void file(string x){
	freopen((x+".in").data(),"r",stdin);
	freopen((x+".out").data(),"w",stdout);
}
int a[500],b[500];
signed main(){
	file("night");
	int c,T;cin>>c>>T;
	while(T--){
		int n,m;cin>>n>>m;
		for(int i=1;i<=n;++i)cin>>a[i];
		for(int j=1;j<=m;++j)cin>>b[j];
		if(c==1||c==2){
			int k=n-m;
			for(int msk=0;msk<(1<<k);++msk){
				deque<int>x(n);
				for(int i=1;i<=n;++i)x[i-1]=a[i];
				for(int i=0;i<k;++i){
					if(msk>>i&1){
						x.push_back(x[0]^x[1]);
						x.pop_front();
						x.pop_front();
					}else{
						x.push_front(x.back()^x[x.size()-2]);
						x.pop_back();
						x.pop_back();
					}
				}
				bool ok=1;
				for(int i=0;i<m;++i)if(x[i]!=b[i+1]){ok=0;
				break;
				}
				if(ok){
					cout<<"Yes"<<endl;
					for(int i=0;i<k;++i)
						cout<<2-(msk>>i&1)<<' ';
					cout<<endl;
					goto ed;
				}
			}
			cout<<"No"<<endl;
			ed:;
		}else if(m==1){
			int x=0;
			for(int i=1;i<=n;++i)x^=a[i];
			if(x==b[1]){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;++i)cout<<"1 ";
				cout<<endl;
			}else cout<<"No"<<endl;
		}else{
			int sx=0;
			for(int i=1;i<=n;++i)sx^=a[i];
			for(int i=1;i<=n;++i){
				int x=0;
				for(int j=i;j<=n;++j){
					if(i==1&&j==n)continue;
					x^=a[j];
					int y=sx^x;
					if(x==b[1]&&y==b[2]){
						int L=i-1,R=n-j;
						if((L-R-2)%3)continue;
						cout<<"Yes"<<endl;
						for(int i=0;i<n-m;++i)cout<<"1 ";
						cout<<endl;
						goto ed1;
					}
					if(x==b[2]&&y==b[1]){
						int L=i-1,R=n-j;
						if((L-R-2)%3)continue;
						cout<<"Yes"<<endl;
						for(int i=0;i<n-m;++i)cout<<"1 ";
						cout<<endl;
					}
				}
			}
			cout<<"No"<<endl;
			ed1:;
		}
	}
	return 0;
}
