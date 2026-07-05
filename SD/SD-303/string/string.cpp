#include <bits/stdc++.h>
#include <stdio.h>
#define ll long long
using namespace std;
int t1;
int n,k;
int c1;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c1>>t1;
	while(t1--){
		cin>>n>>k;
		string s;
		cin>>s;
		int num0=0;
		for(int i=0;i<n;i++) if(s[i]=='0') num0++;
		if(num0==n){
			cout<<"Impossible"<<'\n';
			break;
		}
		bool flag=false;
		string t=s;
		bool ok=false;
		int num=0;
		while(/*!flag*/t.length()-s.length()<1000){
			t="0"+t;
			for(int len1=1;len1<=n;len1++){
				int cnt=0;
				for(int l=0;l<=n-len1;l++){
					for(int i=0;i<min(n,len1);i++){
						if((int)s[i]<=(int)t[l+i]) cnt++;
						if((int)s[i]<(int)t[l+i]) ok=true;
					}
				}
				if(cnt==min(n,len1)&&ok) num++;
			}
			if(num==k){
				flag=true;
				break;
			}else if(num>k){
				flag=false;
				break;
			}
		}
		if(flag){
			cout<<t<<'\n';
		}else{
			cout<<"Impossible"<<'\n';
		}
	}
	return 0;
}
