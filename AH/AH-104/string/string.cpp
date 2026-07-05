#include<bits/stdc++.h>
using namespace std;
int C,T,n,k;
string a;
int ans[1000000],sum,top,b[20],flag3;
bool sf(int l,int r){
	for(int i=l;i<=r;i++){
		if(i-l>=n){
			return 0;
		}
		if(b[i]<a[i-l]-'0'){
			return 1;
		}
		if(b[i]>a[i-l]-'0'){
			return 0;
		}
	}
	if(r-l+1<n){
		return 1;
	}else{
		return 0;
	}
}
void dfs(int deep,int mx){
	if(flag3==1){
		return;
	}
	if(deep>mx){
		//cout<<mx<<endl;
		//for(int i=1;i<=mx;i++){
		//	cout<<b[i]<<" ";
		//}
		//cout<<endl;
		bool flag2=0;
		for(int i=1;i+n-1<=mx;i++){
			bool flag=1;
			for(int j=i;j<i+n;j++){
				if(a[j-i]-'0'!=b[j]){
					flag=0;
					break;
				}
			}
			if(flag){
				flag2=1;
				break;
			}
		}
		if(!flag2){
			return;
		}
		int num=0;
		for(int i=1;i<=mx;i++){
			for(int j=i;j<=mx;j++){
				num+=sf(i,j);
			}
		}
		if(num==k){
			flag3=1;
		}
		return;
	}
	b[deep]=0;
	dfs(deep+1,mx);
	if(flag3==1){
		return;
	}
	b[deep]=1;
	dfs(deep+1,mx);
	if(flag3==1){
		return;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	if(C>=4&&C<=6){
		while(T--){
			cin>>n>>k;
			cin>>a;
			top=0;
			for(int i=1;i<=n;i++){
				ans[i]=0;
				k-=i;
			}
			k++;
			top=n;
			if(k<0){
				cout<<"Impossible"<<endl;
			}else{
				while(k>=0){
					if(k-n+1<0){
						break;
					}
					k=k-n+1;
					ans[++top]=0;
				}
				while(1){
					if(k==0){
						for(int i=1;i<=top;i++){
							cout<<ans[i];
						}
						cout<<endl;
						break;
					}
					ans[++top]=1;
					for(int i=1;i<=n-1;i++){
						if(k-i<0){
							break;
						}
						k-=i;
						ans[++top]=0;
					}
				}
			}
		}
		return 0;
	}
	while(T--){
		flag3=0;
		cin>>n>>k>>a;
		for(int i=n;i<=15;i++){
			dfs(1,i);
			if(flag3==1){
				for(int j=1;j<=i;j++){
					cout<<b[j];
				}
				cout<<endl;
				break;
			}
		}
		if(!flag3){
			cout<<"Impossible"<<endl;
		}
	}
	return 0;
}
