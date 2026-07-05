#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=255;
int cid,T;
int n,m;
int a[MAXN],b[MAXN];

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>cid>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(n<=16){
			bool flag=0;
			for(int mask=0;mask<(1<<n-m)&&!flag;mask++){
				vector<int> c;
				for(int i=1;i<=n;i++) c.push_back(a[i]);
				for(int i=0;i<n-m;i++){
					if(mask>>i&1){
						int v=0;
						v^=*(--c.end());
						c.erase(--c.end());
						v^=*(--c.end());
						c.erase(--c.end());
						c.insert(c.begin(),v);
					}
					else{
						int v=0;
						v^=*(c.begin());
						c.erase(c.begin());
						v^=*(c.begin());
						c.erase(c.begin());
						c.insert(c.end(),v);
					}
				}
				bool ok=1;
				for(int i=0;i<m;i++){
					if(c[i]!=b[i+1]){
						ok=0;
						break;
					}
				}
				if(ok){
					flag=1;
					cout<<"Yes\n";
					for(int i=0;i<n-m;i++){
						if(mask>>i&1) cout<<2<<" ";
						else cout<<1<<" ";
					}
					cout<<endl;
				}
			}
			if(!flag){
				cout<<"No\n";
			}
		}
		else{
			int sum=0;
			for(int i=1;i<=n;i++) sum^=a[i];
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<1<<" ";
				cout<<endl;
			}
			else{
				cout<<"No\n";
			}
		}
	}
	return 0;
}