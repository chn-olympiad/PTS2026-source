//贵阳市第一中学 王文彬 GZ-027
#include<bits/stdc++.h>
using namespace std;
int cc,t,n,m,a[1005],b[1005];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>cc>>t;
	while(t--){
		int g=0;
		cin>>n>>m;
		int l=200,r=n+199;
		for(int i=l;i<=r;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(m==1){
			for(int i=l,j=l;i<=r-m;i++,j+=2){
				g=n+i;
				a[g]=a[j]^a[j+1];
			}
			if(a[g]==b[1]){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++){
					cout<<1<<" ";
				}
				cout<<endl;
			}
			else{
				cout<<"NO"<<endl;
			}
		}
		else{
			bool boo=0;
			if(n-m<=24){
				for(int i=0;i<pow(2,n-m);i++){
					int h=i,c[100]={},d[255]={};
					l=200,r=n+199;
					for(int j=l;j<=r;j++){
						d[j]=a[j];
					}
					bool bo=0;
					for(int j=n-m-1;j>=0;j--){
						if(pow(2,j)>h){
							c[j]=0;
						}
						else{
							h-=pow(2,j);
							c[j]=1;
						}
					}
					for(int j=n-m-1;j>=0;j--){
						if(c[j]==0){
							d[r+1]=d[l]^d[l+1];
							r++;
							l+=2;
						}
						else{
							d[l-1]=d[r]^d[r-1];
							l--;
							r-=2;
						}
					}
					for(int j=l,k=1;j<=r;j++,k++){
						if(d[j]!=b[k]){
							bo=1;
							break;
						}
					}
					if(!bo){
						cout<<"Yes"<<endl;
						boo=1;
						for(int j=n-m-1;j>=0;j--){
							if(c[j]==0){
								cout<<1<<" ";
							}
							else{
								cout<<2<<" ";
							}
						}
						cout<<endl;
						break;
					}
				}
				if(!boo){
					cout<<"No"<<endl;
				}
			}
			else{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++){
					cout<<1<<" ";
				}
				cout<<endl;
			}
		}
	}
	return 0;
}
