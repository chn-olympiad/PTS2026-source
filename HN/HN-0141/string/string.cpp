#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int s[N],t[N],n,k;
void get(int i,int len){
	for(int j=0;j<len;j++){
		if((i&(1<<j))!=0){
			t[j+1]=1;
		}
		else{
			t[j+1]=0;
		}
	}
}
int f(int l,int r){
	int len=(r-l+1);
	for(int i=1;i<=min(len,n);i++){
		if(t[l+i-1]!=s[i]){
		//	cout<<"X ";
			//cout<<t[l+i-1]<<" "<<s[i]<<endl;
			if(t[l+i-1]==1){
				return 2;
			}
			else{
				return 1;
			}
		}
	}
	if(len<n){
		return 1;
	}
	if(len>n){
		return 2;
	}
	return 0;
}
bool check(int len){
	int cnt=0;
	bool ok=false;
	for(int i=1;i<=len;i++){
		for(int j=i;j<=len;j++){
			int t=f(i,j);
			//cout<<i<<" "<<j<<" "<<t<<endl;
			if(t==1){
				cnt++;
			}
			if(t==0){
				ok=true;
			}
		}
	}
	//cout<<cnt<<endl;
	if(ok&&cnt==k){
		return true;
	}
	else{
		return false;
	}
}
void print(int len){
	for(int i=1;i<=len;i++){
		cout<<t[i];
	}
	cout<<endl;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	if(c>=1&&c<=3){
		while(t--){
			cin>>n>>k;
			for(int i=1;i<=n;i++){
				char x;
				cin>>x;
				s[i]=x-'0';
				//cout<<s[i];
			}
			//cout<<endl;
			bool ok=false;
			for(int len=n;len<=15;len++){
				if(ok) break;
				for(int i=0;i<1<<len;i++){
					get(i,len);
				//	print(len);
					if(check(len)==true){
						print(len);
						ok=true;
						break;
					}
				}
			}
			if(!ok) cout<<"Impossible"<<endl;
		}
	}
	
	return 0;
}