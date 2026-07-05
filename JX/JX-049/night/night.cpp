#include <iostream>
#include <algorithm>
using namespace std;
const int N=253;
int cid,T,n,m;
long long a[N],b[N],x,y;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>cid>>T;
	while(T--){
		cin>>n>>m;
		x=y=0ll;
		for(int i=0;i<n;i++){
			cin>>a[i];
			x^=a[i];
		}
		for(int i=0;i<m;i++){
			cin>>b[i];
			y^=b[i];
		}
		if(n<m)cout<<"No\n";
		else if(n==m){
			bool op=false;
			for(int i=0;i<n;i++){
				if(a[i]!=b[i]){
					op=true;
					break;
				}
			}
			cout<<(op?"No":"Yes\n")<<'\n';
		}
		else if(x==y){
			cout<<"Yes\n";
			for(int i=m;i<n;i++)cout<<"2 ";
			cout<<'\n';
		}
		else cout<<"No\n";
	}
	return 0;
}
