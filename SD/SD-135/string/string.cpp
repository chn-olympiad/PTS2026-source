#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
bool _a;
string s;
bool check(string now,int k){
	int n=now.size();
	now=" "+now;
	int flag=0;
	for(int l=1;l<=n;l++){
		string fw=" ";
		for(int r=l;r<=n;r++){
			fw+=now[r];
			if(fw==s){
				flag=1;
				break;
			}
		}
		if(flag){
			break;
		}
	}
	if(flag==0){
		return 0;
	}
	int cnt=0;
	for(int l=1;l<=n;l++){
		string fw=" ";
		for(int r=l;r<=n;r++){
			fw+=now[r];
			if(fw<s){
				cnt++;
			}
		}
	}
	return cnt==k;
}
void bf(int n,int k){
	for(int l=n;l<=15;l++){
		for(int i=0;i<=(1<<l)-1;i++){
			string now="";
			for(int j=0;j<l;j++){
				if(i&(1<<j)){
					now+='1';
				}
				else{
					now+='0';
				}
			}
			if(check(now,k)){
				cout<<now<<"\n";
				return ;
			}
		}
	}
	cout<<"Impossible\n";
}
bool spA(){
	for(int i=1;i<s.size();i++){
		if(s[i]!='0')	return 0;
	}
	return 1;
}
bool spB(){
	for(int i=1;i<s.size();i++){
		if(s[i]!='1')	return 0;
	}
	return 1;
}
int f[300010];
vector<int> ans[3010];
void workA(int n,int k){
	if((k-(n-2)*(n-1)/2-(n-1)*2)<0){
		cout<<"Impossible\n";
		return ;
	}
	memset(f,0x3f,sizeof(f));
	for(int i=0;i<=k;i++){
		ans[i].clear();
	}
	f[0]=0;
	for(int i=0;i<=k;i++){
		for(int j=n-1;j>=1;j--){
			if(i+(j+1)*j/2<=k){
				if(f[i+(j+1)*j/2]>f[i]+(i!=0)+j){
					f[i+(j+1)*j/2]=f[i]+(i!=0)+j;
					ans[i+(j+1)*j/2]=ans[i];
					ans[i+(j+1)*j/2].push_back(j);
				}
			}
		}
		for(int l=1;l<=2000;l++){
			if(i+(n-2)*(n-1)/2+l*(n-1)<=k){
				if(f[i+(n-2)*(n-1)/2+l*(n-1)]>f[i]+(i!=0)+l+n-2){
					f[i+(n-2)*(n-1)/2+l*(n-1)]=f[i]+(i!=0)+l+n-2;
					ans[i+(n-2)*(n-1)/2+l*(n-1)]=ans[i];
					ans[i+(n-2)*(n-1)/2+l*(n-1)].push_back(l+n-2);
				}
			}
		}
	}
//	cerr<<f[k]<<"\n";
	for(int i=ans[k].size()-1;i>=0;i--){
		for(int j=1;j<=ans[k][i];j++){
			cout<<'0';
		}
		if(i!=0){
			cout<<'1';
		}
	}
	cout<<"\n";
}
bool _b;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
//	cerr<<abs(&_a-&_b)*1.0/1024/1024<<"     MB\n\n\n";
	int c,T;
	cin>>c>>T;
	while(T--){
		int n,k;
		cin>>n>>k;
		cin>>s;
		s=" "+s;
		if(c<=3){
			bf(n,k);
		}
		else if(spA() || (c>=4 && c<=6)){
			if(s==" 0" && k){
				cout<<"Impossible\n";
				continue;
			}
			workA(n,k);
		}
		
	}
	return 0;
}

