#include<bits/stdc++.h>
using namespace std;
const int N=305;
int c,t,n,k,s[N],ts[N];
char cs[N];
int l0=INT_MAX;

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	ios::sync_with_stdio(false);
//	cin.tie(0);
//	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>cs+1;
		for(int i=1;i<=n;i++)  s[i]=cs[i]-'0';
		if(c<=3){
			int fd=0;
			for(int l=1;l<=15;l++){
				for(int i=0;i<(1<<l);i++){
					for(int j=1;j<=l;j++){
						ts[j]=((i>>(j-1))&1);
					}
					int res=0;
					int fs=0;
				//	for(int j=1;j<=l;j++)  cout<<ts[j];
				//	cout<<endl;
					for(int j=1;j<=l;j++){
						int fl=0;
						for(int k=j;k<=l;k++){
							if(fl==0){
								if(ts[k]>s[k-j+1]){
									break;
								}
								else if(ts[k]<s[k-j+1]) fl=-1;
								else if(ts[k]==s[k-j+1] && k-j+1==n){
									fs=1;
									break;
								} 
							} 
							if((fl==0 && (k-j+1)<n) || fl==-1)  res++;
						}
					}
					if(res==k && fs){
					//	cout<<"res"<<endl;
						for(int j=1;j<=l;j++){
							cout<<ts[j];
						}
						cout<<endl;
						fd=1;
						break;
					}
				}
				if(fd) break;
			}
			if(!fd)  cout<<"Impossible"<<endl;
		}
		else if(c>=4 && c<=6){
		    int res=(n*n+1)/2-1;
		    if(res==k){
		    	for(int i=1;i<=n;i++)  cout<<s[i];
		    	cout<<endl;
		    	continue;
			}
			else if(res>k){
				cout<<"Impossible"<<endl;
				continue;
			}
			else{
				for(int i=1;i<=n;i++)  cout<<s[i];
				while(k-res>=2*(n-1)) cout<<'0',res+=(n-1);
				for(int j=n-1;j>=1;j++){
					if(k-res>(j*(j+1))/2){
						cout<<1;
						for(int k=1;k<=j;k++)  cout<<0;
						res+=(j*(j+1))/2;
					} 
				}
				cout<<endl;
			}
		}
		else{
			cout<<"Impossible"<<endl;
		}
	}
	return 0;
} 
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/
