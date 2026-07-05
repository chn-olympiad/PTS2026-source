#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,k,a1,a0;
string s;
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		a1=a0=1;
		for(int i=0;i<s.size();i++){
			if(s[i]==1)a0=0;
			else a1=0;
		}
		if((!a0)&&(!a1)){
			cout<<"Impossible"<<endl;
		}
		else if(a1){
			cout<<"Impossible"<<endl;
		}
		else{
			int m=ceil((-1+ceil(sqrt(8*k)))/2);
			//cout<<m<<endl;
			int cha=m*(m+1)/2-k;
			if(m<n){
				cout<<"Impossible"<<endl;
			}
			else{
				if(cha==0){
					for(int i=1;i<=m;i++)cout<<0;
					cout<<endl;
				}
				else{
					//cout<<cha<<endl;
					int l1=0,r1=0;
					int f=0;
					for(int l=1;l<=m;l++){
						if(f)break;
						for(int r=l+n-1;r<=m;r++){
							//cout<<l<<" "<<r<<endl;
							int kk=m-r+1;
							int len=r-l+1-n+1;
							if(len*kk+len*(len-1)/2==cha){
								l1=l,r1=r;
								f=1;break;
							}
							else if(len*kk+len*(len-1)/2>cha)break;
						}
					}
					for(int i=1;i<=m;i++){
						if(i>=l1&&i<=r1)cout<<1;
						else cout<<0;
					}	
					cout<<endl;
				}
			}
		}
	}
	return 0;
}
