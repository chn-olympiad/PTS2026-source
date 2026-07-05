#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,T,n,k,q[55];
string s,s1;
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	for(int i=1;i<=50;i++){
		q[i]=q[i-1]+i;
	}
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(c>=1&&c<=3){
			int f=0,ct=0,ed=0;
			for(int h=n;h<=15&&!ed;h++){
				for(int i=0;i<=(1<<h)-1&&!ed;i++){
					f=ct=0;
					for(int j=h;j>=1;j--){
						s1="";
						for(int k=j;k>=1;k--){
							s1=s1+char('0'+((i>>(k-1))&1));
							if(s==s1){
								f=1;
								//cout<<s<<" "<<s1<<"*\n";
							}
							if(s>s1){
								//cout<<s<<" "<<s1<<"#\n";
								ct++;
								//cout<<ct<<"\n";
							}
						}
					}
					if(ct==k&&f){
						ed=1;
						string ans="";
						for(int j=h;j>=1;j--){
							ans=ans+char('0'+((i>>(j-1))&1));
						}
						cout<<ans<<"\n";
					}
				}					
			}
			if(!ed){
				cout<<"Impossible\n";
			}
			continue;
		}
		if(c>=4&&c<=6){
			k-=n*(n+1)/2-1;
			if(k<0){
				cout<<"Impossible\n";
				continue;
			}
			int j=k%(n-1),l=0;
			for(int i=1;i<=k/(n-1);i++){
				cout<<'0';
			}
			k%=(n-1);
			while(k){
				if(q[j]>k){
					j--;
				}else{
					if(l)cout<<'1';
					for(int i=1;i<=j;i++){
						cout<<'0';
					}
					k-=q[j];
					l=1;
				}
			}
		}
	}
	return 0;
}
