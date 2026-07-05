#include<bits/stdc++.h>
using namespace std;
int a[304],s[304],d[304],a1[1004];
int pd,ans,ans1[304];
int n,m,z,x;
bool check(){
	for(int i=1;i<=n;i++){
		a1[i+300]=a[i];
	}
	int l=301,r=n+300;
	for(int i=1;i<=x;i++){
		if(d[i]==1){
			r++;
			a1[r]=a1[l]^a1[l+1];
			l+=2;
		}
		else{
			l--;
			a1[l]=a1[r]^a1[r-1];
			r-=2;
		}
	}
	for(int i=l;i<=r;i++){
		if(a1[i]!=s[i-l+1])return 0;
	}
	return 1;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		pd=0,ans=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>s[i];
		}
		if(m==1){
			pd=1;
			ans=n-m;
			for(int i=1;i<ans;i++)ans1[i]=1;
		}
		else if(n==m){
			ans=0;pd=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=s[i]){pd=0;break;}
			}
		}
		else if(n-m<=15){
			z=pow(2,n-m),x=n-m;
			for(int i=0;i<z;i++){
				for(int j=1;j<=x;j++){
					d[j]=((i>>(j-1))&1)+1;
				}
				if(check()){
					pd=1;
					ans=x;
					for(int j=1;j<=x;j++){
						ans1[j]=d[j];
					}
					break;
				}
			}
		}
		else if(m==2){
			ans=n-m;
			int res=0,l1,r1;
			for(int i=1;i<=n;i++){
				res=0;
				for(int j=i;j<=n;j++){
					res^=a[j];
					if(res==s[1]||res==s[2]){
						l1=i,r1=j,pd=0;
						int ll=i-1,rr=n-j,pdd1=j-i+1,pdd2=0;
						if((ll*2+rr)%3!=0){
							if(res==s[1]&&((ll*2+rr)%3==1&&(j-i+1)%3==1)||(ll*2+rr)%3==2&&(j-i+1)%3==2)pd=1;
							if(res==s[2]&&((ll*2+rr)%3==2&&(j-i+1)%3==1)||(ll*2+rr)%3==1&&(j-i+1)%3==2)pd=1;
						}
						if(pd){
							for(int i=1;i<=ans;i++){
								if(ll>=2){
									ans1[i]=1;
									ll-=2;rr++;
								}
								else if(rr>=2){
									ans1[i]=2;
									rr-=2;ll++;
								}
								else if(pdd1>=2){
									ans1[i]=1;
									pdd1-=2;pdd2++;
								}
								else{
									ans1[i]=2;
									pdd2-=2;pdd1++;
								}
							}
						}
						if(pd)break;
					}
				}
				if(pd)break;
			}
		}
		if(pd){
			cout<<"Yes\n";
			for(int i=1;i<=ans;i++){
				cout<<ans1[i]<<" ";
			}
			cout<<"\n";
		}
		else{
			cout<<"No\n";
		}
	}
	return 0;
}
