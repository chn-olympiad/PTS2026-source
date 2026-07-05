#include<bits/stdc++.h>
using namespace std;
int c,t;
int n,k,l,num[20];
int a[2005],f[2005],pos;
string s;
bool check(){
	bool f2=0;
	for(int i=0;i<l;i++){
		int f=0;
		for(int j=i;j<i+n;j++){
			if(num[j]==(s[j-i]-'0')){
				f++;
			}else{
				break;
			}
		}
		if(f==n){
			f2=1;
			break;
		}
	}
	if(!f2){
		return false;
	}
	int ans=0;
	for(int i=0;i<l;i++){
		for(int j=i;j<l;j++){
			if((j-i)<n){
				if((num[j]+'0')<s[j-i]){
					ans+=(l-j);
					break;
				}else{
					if((num[j]+'0')>s[j-i]){
						break;
					}else{
						ans+=((j-i+1)<n);
					}
				}
			}else{
				break;
			}
		}
	}
	return ans==k;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		pos=0;
		if(c<=3){
			bool f=1;
			for(int i=n;i<=15;i++){
				l=i;
				for(int j=0;j<(1<<i);j++){
					for(int k=0;k<i;k++){
						num[k]=int(bool(j&(1<<k)));
					}
					if(check()){
						for(int k=0;k<i;k++){
							cout<<num[k];
						}
						cout<<"\n";
						f=0;
						break;
					}
				}
				if(!f){
					break;
				}
			}
			if(f){
				cout<<"Impossible\n";
			}
			continue;
		}
		if(c<=6){
			if(n==1){
				cout<<"Impossible\n";
			}else{
				for(int i=1;i<=k;i++){
					if(i>=n) a[i]=(n-1)*(2*i-n+2)/2;
					else a[i]=i*(i+1)/2;
					if(a[i]>k){
						pos=i-1;
						a[i]=0;
						break;
					}
				}
				if(a[n]==0){
					cout<<"Impossible\n";
				}else{
					
				}
			}
			continue;
		}else{
			cout<<"Impossible\n";
		}
	}
	return 0;
}
