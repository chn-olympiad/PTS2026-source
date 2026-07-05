#include<bits/stdc++.h>
using namespace std;
const int N=255;
long long c,t,n,m,a[N],b[N];
deque<long long>d;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(n==m){
			int fl=0;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					fl=1;
					break;
				}
			}
			if(!fl){
				cout<<"Yes\n"<<"\n";
				continue;
			}
		}
		if(c<=2){
			int fll=0;
			for(int i=0;i<(1<<(n-m));i++){
				d.clear();
				for(int j=1;j<=n;j++){
					d.push_back(a[j]);
				}
				for(int j=0;j<n-m;j++){
					if((i>>j)&1){
						long long x=d.front();
						d.pop_front();
						long long y=d.front();
						d.pop_front();
						d.push_back(x^y);
					}
					else{
						long long x=d.back();
						d.pop_back();
						long long y=d.back();
						d.pop_back();
						d.push_front(x^y);
					}
				}
				int fl=0;
				for(int j=1;j<=m;j++){
					long long x=d.front();
					d.pop_front();
					if(a[j]!=x){
						fl=1;
						break;
					}
				}
				if(fl){
					continue;
				}
				else{
					cout<<"Yes\n";
					for(int j=0;j<n-m;j++){
						if((i>>j)&1){
							cout<<"1 ";
						}
						else cout<<"2 ";
					}
					cout<<"\n";
					fll=1;
					break;
				}
			}
			if(fll) continue;
		}
		int mx=0,mxx=0,sum;
		for(int i=1;i<=n;i++){
			sum=0;
			for(int j=0;;j++){
				if((a[i]>>j)==0){
					sum=j;
					break;
				}
			}
			mx=max(mx,sum);
		}
		for(int i=1;i<=m;i++){
			sum=0;
			for(int j=0;;j++){
				if((b[i]>>j)==0){
					sum=j;
					break;
				}
			}
			mxx=max(mxx,sum);
		}
		if(mxx>mx){
			cout<<"No\n";
		}
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<"1 ";
			}
			cout<<"\n";
		}
	}
	return 0;
}
