#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=8080;
const int INF=0x3f3f3f3f;
int c,t,n,k,S[110],ans,T[N],f[N],p,m[N];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	for(int i=1;i<=120;i++)S[i]=i*(i+1)/2,if(S[i]<=5000)T[S[i]]=i;
	for(int i=1;i<=5000;i++){
		if(T[i])f[i]=T[i] +1,m[i]=T[i];
		else{
			int tmp=lower_bound(S+1,S+101,i)-S;
			if(S[tmp]>i)tmp--;
			if(S[tmp]<=i)f[i]=T[S[tmp]]+1+f[i-S[tmp]],m[i]=T[S[tmp]];
			else f[i]=INF; 
		}
	}
	while(t--){
		cin>>n>>k;
		ans=0;
		string s,a;
		cin>>s;
		if((c>=4&&c<=6)){
			int now=n*(n+1)/2;
			now--;
			if(now>k){
				cout<<"Impossible"<<endl;
				continue;
			}
			else if(now==k){
				cout<<s<<endl;
				continue;
			}
			else{
				int res=k-now,tmp=0;
				ans=INF;
				for(int i=0;i*(n-1)<=res;i++){
					int h=i*(n-1);
					if(ans>i+f[res-h]&&m[res-h]<n){
						ans=i+f[res-h];
						tmp=res-h;
						p=i;
					}
				}
				for(int i=1;i<=p;i++)s+="0";
				while(tmp){
					for(int i=n;i>=1;i--){
						if(S[i]<=tmp){
							tmp-=S[i];
							a+="1";
							for(int j=1;j<=i;j++)a+="0";
						}
					}
				}
				cout<<s<<a<<endl;
			}
		}
	}	
	return 0;
}


