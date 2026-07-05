#include<bits/stdc++.h>
using namespace std;
int Tid,Turn,n,k,f[4005][2005],g[100][100][2005];
string s;
inline int count(int x){
	if(x<n)return x*(x+1)/2;
	return (n-1)*(x+1)-n*(n-1)/2;
}void Main(){
	cin>>n>>k>>s;
	if(Tid<=3){
		for(int l=1;l<=15;++l){
			for(int S=0;S<1<<l;++S){
				int sum=0,flag=0;
				for(int i=0;i<l;++i){
					int ok=1;
					for(int j=0;i+j<l;++j){
						if(ok){
							if((S>>i+j&1)<s[j]-'0')ok=0;
							else if((S>>i+j&1)>s[j]-'0')break;
						}if(j==n-1&&ok){
							flag=1;
							break;
						}++sum;
					}
				}if(flag&&sum==k){
					for(int i=0;i<l;++i)cout<<(S>>i&1);
					cout<<'\n';
					return;
				}
			}
		}cout<<"Impossible\n";
		return;
	}if(Tid<=6){
		if(n*(n+1)/2-1>k){
			cout<<"Impossible\n";
			return;
		}memset(f,0,sizeof(f));
		for(int i=n;i<4005;++i){
			if(count(i)<=k)f[i][count(i)]=i;
			for(int j=0;j<=k;++j){
				for(int p=i-2;p>=n;--p){
					int x=i-p-1;
					if(count(x)>j)break;
					if(f[p][j-count(x)]){
						f[i][j]=x;
						break;
					}
				}
			}if(f[i][k]){
				int u=i,v=k;
				string s;
				for(;;){
					int x=f[u][v];
					for(int i=0;i<x;++i)cout<<"0";
					if(u==x)break;
					cout<<"1";
					u-=x+1,v-=count(x);
				}cout<<'\n';
				return;
			}
		}cout<<"Impossible\n";
		return;
	}if(Tid<=9){}
	cout<<"Impossible\n";
}signed main(){
	freopen("string.in","r",stdin);freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	for(cin>>Tid>>Turn;Turn--;)Main();
}