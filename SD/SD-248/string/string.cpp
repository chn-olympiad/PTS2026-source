#include<iostream>
#include<vector>
using namespace std;
int t,idx,n,k;
string s;
vector<string> v[20];
void dfs(string s,int w,int las){
	if(w==las){
		v[las].push_back(s);
		return;
	}
	dfs(s+"0",w+1,las);
	dfs(s+"1",w+1,las);
	
}
long long ksm(long long a,long long b){
	long long res=1;
	while(b){
		if(b%2==1)res*=a;
		a=a*a;
		b/=2;
	} 
	return res;
}
bool check(string u){
	int l=u.size(),cnt=0;
	for(int i=0;i<l;i++){
		for(int j=0;i+j<l;j++){
			if(u[i+j]>s[j]){
				break;
			}
			else if(u[i+j]<s[j]){
				cnt+=l-i-j;
				break;
			}
			else{
				if(j==n-1){
					break;
				}
				cnt++;
			}
		}
	}
	if(cnt==k)return 1;
	return 0;
}
bool check1(string s1){
	int l=s1.size();
	string ne;
	for(int i=0;i<l-n+1;i++){
		ne="";
		for(int j=0;j<n;j++)ne=ne+s1[i+j];
		if(ne==s)return 1;
	}
	return 0;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>idx>>t;
	if(idx>=1 && idx<=3){
		v[0].push_back("");
		for(int i=1;i<=15;i++){
			dfs("",0,i);
		}
	}
	while(t--){
		cin>>n>>k>>s;
		if(idx>=1 && idx<=3){
			bool f=0;
			for(int i=n;i<=15;i++){
				for(int j=0;j<ksm(2,i);j++){
					if(check(v[i][j]) && check1(v[i][j])){
						cout<<v[i][j]<<'\n';
						f=1;
						break;
					}				
				}
				if(f)break;
			}
			if(f==0){
				cout<<"Impossible"<<'\n';
			}
		}
		else cout<<"Impossible"<<'\n';
	}
	return 0;
}
