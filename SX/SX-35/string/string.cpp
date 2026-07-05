#include<bits/stdc++.h>
using namespace std;
const int N=3e5+5;
int zer[N];
string s,tmp,t;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	bool flag,god,ans,is0;
	int n,k;
	zer[1]=0;
	for(int i=2;i<N;i++){
		zer[i]=zer[i-1]+i;
	}
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		is0=1;
		for(int i=0;i<s.size();i++){
			if(s[i]=='1')is0=0;
		}
		if(is0){
			if(n==1){
				cout<<"Impossible"<<'\n';
				continue;
			}
			int cnt=zer[n];
			for(int i=1;i<N;i++){
				cout<<cnt<<'\n';
				if(cnt>k){
					cout<<"Impossible"<<'\n';
					break;
				}
				if(cnt==k){
					cout<<s;
					for(int j=1;j<=i;j++)cout<<'0';
					cout<<'\n';
					break;
				}
				cnt+=n-1;
			}
			continue;
		}
		ans=0;
		for(int i=n;i<=15;i++){
			if(ans)break;
			int mask=1<<i;
			ans=0;
			for(int j=0;j<mask;j++){
				flag=god=0;
				tmp='0'+(j>>(i-1)&1);
				for(int p=i-1;p>=1;p--){
					tmp+='0'+(j>>(p-1)&1);
				}
				for(int p=0;p<i;p++){
					if(tmp.substr(p,n)==s){
						flag=1;
						break;
					}
				}
				if(!flag)continue;
				int cnt=0;
				for(int p=0;p<i;p++){
					if(god==1)break;
					for(int q=p;q<i;q++){
						if(tmp.substr(p,q-p+1)<s)cnt++;
						else if(tmp.substr(p,q-p+1)>s)break;
						if(cnt>k){
							god=1;
							break;
						}
					}
				}
				if(cnt==k){
					cout<<tmp<<'\n';
					ans=1;
					break;
				}
			}
		}
		if(!ans)cout<<"Impossible"<<'\n';
	}
	return 0;
}