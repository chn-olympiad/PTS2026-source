#include <iostream>
using namespace std;
const int N=20;
int c,test,n,k,ans;
int s[N],t[N];
char ss[N];
bool check(int tt){
	bool ok=0;
	int now=0;
	for(int i=1;i<=ans;i++){
		for(int j=i;j<=ans;j++){
			if(j-i+1!=n) continue;
			int okk=0;
			int len=j-i+1;
			for(int k=i;k<=i+min(len,n)-1;k++){
				if(t[k]<s[k-i+1]){
					okk=-1;
					break;
				}
				else if(t[k]>s[k-i+1]){
					okk=1;
					break;
				}
			}
			if(okk==0&&len==n){
				ok=1;
				break;
			}
		}
	}
	if(!ok) return 0;
	for(int i=1;i<=ans;i++){
		for(int j=i;j<=ans;j++){
			int okk=0;
			int len=j-i+1;
			for(int k=i;k<=i+min(len,n)-1;k++){
				if(t[k]<s[k-i+1]){
					okk=-1;
					break;
				}
				else if(t[k]>s[k-i+1]){
					okk=1;
					break;
				}
			}
			if(okk<0||(okk==0&&len<n)) ++now;
		}
	}
	if(now==k) return 1;
	return 0;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>c>>test;
	while(test--){
		cin>>n>>k>>ss;
		for(int i=1;i<=n;i++) s[i]=ss[i-1]-'0';
		bool ok=0;
		for(ans=n;ans<=15;ans++){
			for(int tt=0;tt<(1<<ans);tt++){
				int xx=tt;
				for(int j=1;j<=ans;j++){
					t[j]=xx&1;
					xx>>=1;
				}
				if(check(tt)){
					ok=1;
					for(int i=1;i<=ans;i++) cout<<t[i];
					cout<<'\n';
					break;
				}
			}
			if(ok) break;
		}
		if(!ok) cout<<"Impossible\n";
		
	}
	
	
	
	
	return 0;
}
