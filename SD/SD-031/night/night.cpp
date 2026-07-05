#include<bits/stdc++.h>
using namespace std;
#define bug puts("!!!!!!!!!");
int id,t,n,m,a[255],b[25],c[260],l,r,copa[255];
bool isans;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>id>>t;
	if(id==1&&id==2||id==0){
		while(t--){
			isans=0;
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			if(n==m){
				bool flag=1;
				for(int i=1;i<=n;i++){
					if(a[i]!=b[i]){
						flag=0;
					}
				}
				if(flag){
					cout<<"Yes"<<endl;
					cout<<endl;
				}
				else{
					cout<<"No"<<endl;
				}
				continue;
			}
			for(int siz=0,cntt,t;siz<(1<<(n-m));siz++){
				cntt=0;
				t=siz;
				memset(c,0,sizeof(c));
				while(t!=0){
					cntt++;
					if(t&1){
						c[cntt]=1;
					}
					t/=2;
				}
				for(int i=1;i<=n;i++){
					copa[i+n]=a[i];
				}
				l=1+n,r=n+n;
				for(int i=1;i<=n-m;i++){
					if(c[i]==0){
						copa[r+1]=copa[l]^copa[l+1];
						l=l+2;
						r+=1;
					}
					else{
						copa[l-1]=copa[r]^copa[r-1];
//						cout<<copa[r]<<" "<<copa[r-1]<<endl;
						r-=2;
						l-=1;
					}
				}
//				if(siz==1){
//					for(int i=l;i<=r;i++){
//						cout<<copa[i]<<" ";
//					}
//					return 0;
//				}
				bool flag=1;
				for(int i=l;i<=r;i++){
					if(copa[i]!=b[i-l+1]){
						flag=0;
						break;
					}
				}
				if(flag){
					cout<<"Yes"<<endl;
					for(int i=1;i<=n-m;i++){
						cout<<c[i]+1<<" ";
					}
					cout<<endl;
					isans=1;
					break;
				}
			}
			if(isans){
				continue;
			}
			cout<<"No"<<endl;
		}
	}
	if(id==3){
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			int sum;
			sum=a[1];
			for(int i=2;i<=n;i++){
				sum=sum^a[i];
			}
			if(sum==b[1]){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++){
					cout<<1<<" ";
				}
				cout<<endl;
			}
			else{
				cout<<"No"<<endl;
			}
		}
	}
	return 0;
}

