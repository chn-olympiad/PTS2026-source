#include<bits/stdc++.h>
using namespace std;
const int N=260;
int id,t,n,m,a[N],b[N],c[N],bb[N];
void init(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	for(int i=1;i<=m;i++)
		cin>>b[i];
}
deque<int>Q;
void solve(){
	if(n==m){
		int cnt=0;
		for(int i=1;i<=n;i++)
			cnt+=(a[i]==b[i]);
		if(cnt==n){
			cout<<"Yes\n\n";
			return ;
		}
	}
	if(id<=2||id==17||id==18||id==19){
		int len=n-m;
		for(int i=0;i<1<<len;++i){
			while(!Q.empty())
				Q.pop_back();
			for(int j=1;j<=n;j++)
				Q.push_back(a[j]);
			for(int j=0;j<len;j++){
				if((i>>j)&1){
					int x=Q.front();Q.pop_front();
					int y=Q.front();Q.pop_front();
					Q.push_back(x^y);
				}
				else{
					int x=Q.back();Q.pop_back();
					int y=Q.back();Q.pop_back();
					Q.push_front(x^y);
				}
			}
			bool ok=1;
			for(int j=1;j<=m;j++){
				int x=Q.front();Q.pop_front();
	//			cout<<x<<" ";
				if(x!=b[j]){
					ok=0;
					break;
				}
	//			cout<<"\n";
			}
			if(ok){
				cout<<"Yes\n";
				for(int j=0;j<len;j++){
					if((i>>j)&1)
						cout<<1<<" ";
					else
						cout<<2<<" ";
				}
				cout<<"\n";
				break;
			}
			if(i+1==(1<<len) && !ok){
				cout<<"No\n";
				break;
			}
		}
	}
	if(id==3){
		int res=0;
		for(int i=1;i<=n;i++)
			res^=a[i];
		if(res==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++)
				cout<<1<<" ";
			cout<<"\n";
		}
		else
			cout<<"No\n";
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(NULL);
	cin>>id>>t;
	while(t--)
		init(),solve();
	return 0;
}
/*
0 1
3 2
3 4 2
6 3
*/
