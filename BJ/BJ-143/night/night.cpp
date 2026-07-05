#include<bits/stdc++.h>
using namespace std;
#define dbg(x) cerr<<#x":"<<(x)<<' '
#define dbe(x) cerr<<#x":"<<(x)<<endl
#define eb emplace_back
#define ep emplace
#define endl '\n'
using ll=long long;
using vi=vector<int>;
using vl=vector<ll>;
using tp=tuple<int,int>;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int C,T;
	cin>>C>>T;
	while(T--){
		int n,m;
		cin>>n>>m;
		vi a(n+1),b(m+1);
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		
		if(1<=C&&C<=2){
			vi c(n*3+1);
			for(int i=1;i<=n;i++)c[i+n]=a[i];
			int k=n-m;
			//dbe(k);
			bool ok=false;
			for(int i=0;i<(1<<k);i++){
				//dbe(i);
				int l=n+1,r=n*2;
				vi d=c;
				for(int j=0;j<k;j++){
					if(i>>j&1){
						d[--l]=d[r]^d[r-1];
						r-=2;
					}else{
						d[++r]=d[l]^d[l+1];
						l+=2;
					}
				}
				//dbg(l),dbe(r);
				//for(int j=l;j<=r;j++)cerr<<d[j]<<" \n"[j==r];
				bool sf=true;
				for(int i=1;i<=m;i++){
					if(d[l+i-1]!=b[i]){sf=false;break;}
				}
				if(sf){
					ok=true;
					cout<<"Yes\n";
					for(int j=0;j<k;j++){
						cout<<1+(i>>j&1)<<' ';
					}
					cout<<endl;
					break;
				}
			}
			if(!ok)cout<<"No\n";
			continue;
		}
		
		if(m==1){
			int xsum=0;
			for(int i=1;i<=n;i++)xsum^=a[i];
			if(xsum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++)cout<<"1 ";
				cout<<endl;
			}else{
				cout<<"No\n";
			}
		}
	}
	return 0;
}