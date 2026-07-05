#include<bits/stdc++.h>
using namespace std;
long long c,t,n,k,op=1e18+7,bo=0;
char s[205],ss[205],sc[205];
void abc(long long a1){
	if(a1-1<=op-1){
		a1--;
		long long bo1=0,bot=0;
		for(int i=1;i<=a1-n+1;i++){
			bot=1;
			for(int j=1;j<=n;j++){
				if(s[j]!=ss[i+j-1]){
					//cout<<s[j]<<" "<<ss[i+j-1]<<endl;
					bot=0;
					break;
				}
			}
			if(bot==1){
				bo1=1;
				break;
			}
		}
		if(bo1==1){
			//cout<<a1<<endl;
			long long tj=0;
			for(int l=1;l<=a1;l++){
				for(int r=l;r<=a1;r++){
					bot=0;
					for(int i=l;i<=r;i++){
						if(s[i-l+1]>=ss[i]+1){
							bot=1;
							break;
						}
						if(s[i-l+1]<=ss[i]-1){
							bot=2;
							break;
						}
						if(i-l+1==n){
							break;
						}
					}
					if(bot==1||(bot==0&&r-l+1<=n-1)){
						tj++;
					}
				}
			}
			if(tj==k){
				op=a1;
				for(int i=1;i<=a1;i++){
					sc[i]=ss[i];
				}
			}
		}
		a1++;	
	}
	if(a1>=16){
		return ;
	}
	if(a1>=op){
		return ;
	}
	ss[a1]='0';
	abc(a1+1);
	if(a1>=op){
		return ;
	}
	ss[a1]='1';
	abc(a1+1);
	return ;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			cin>>s[i];
		}
		op=1e18+7;
		abc(1);
		if(op>=1e9){
			cout<<"Impossible"<<endl;
		}
		else{
			for(int i=1;i<=op;i++){
				cout<<sc[i]<<"";
			}
			cout<<endl;
		}
	}
	return 0;
}
