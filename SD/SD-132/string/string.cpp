#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s,s1="",s2="";
int main(){
	cin>>c>>t;
	while(t--){
		int ans=1e8;
		cin>>n>>k>>s;
		if(c<=3){
			for(int i=0;i<(1<<n);i++){
				s1="";
				int cnt=0,cnt1;
				for(int j=n-1;j>=0;j--){
					if((i>>j)&1){
						s1+="1";
					}
					else{
						s1+="0";
					}
				}
				for(int i=0;i<n;i++){
					for(int j=i;j<n;j++){
						s2="";
						for(int k=i;k<=j;k++){
							s2+=s[k];
						}
						if(s1>s2){
							cnt++;
						}
						if(s1==s2){
							cnt1++;
						}
					}
				}
				int sum=n;
				for(int i=0;i<n;i++){
					int fl=1;
					for(int j=1;i+j-1<=n;j++){
						if(s1[i+j-1]!=s[j-1]){
							fl=0;
							break;
						}
					}
					if(fl){
						sum=i;
					}
				}
				if(sum==0){
					if(cnt==k){
						ans=min(ans,n+sum);
					}
					else if(cnt+cnt1==k){
						ans=min(ans,n+1);
					}
				}
				else{
					if(cnt+cnt1==k){
						ans=min(ans,n+sum);
					}
				}
			}
			if(ans==1e8){
				cout<<"Impossible"<<'\n';
			}
			else{
				cout<<ans<<'\n';
			}
		}
	}
	return 0;
}
