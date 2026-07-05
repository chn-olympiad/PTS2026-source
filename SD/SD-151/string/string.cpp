#include<bits/stdc++.h>
using namespace std;
int n,q,t;
char c[205];
void sol(){
	cin>>n>>q;
	scanf("%s",c+1);
	for(int i=1;i<=15;i++){
		for(int j=0;j<(1<<i);j++){
			bool f=0;int cnt=0;
			for(int k=0;k<=i-n;k++){
				bool t=1;
				for(int l=1;l<=n;l++){
					if(c[l]-'0'!=((j>>(k+l-1))&1)){
						t=0;
					}
				}f|=t;
			}
			if(f==0)continue;
			for(int k=1;k<=i;k++){
				for(int l=k;l<=i;l++){
					if(c[l-k+1]-'0'>((j>>(l-1))&1)){
						cnt+=i-l+1;
						break;
					}
					else if(c[l-k+1]-'0'<((j>>(l-1))&1)){
						break;
					}
					else if(l-k+1<n){
						cnt++;
					}
					else break;
				}
			}
			if(cnt==q){
				for(int k=0;k<i;k++){
					putchar('0'+((j>>k)&1));
				}
				putchar('\n');
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C;
	cin>>C>>t;
	while(t--)sol();
	return 0;
}

