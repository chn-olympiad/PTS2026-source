#include <iostream>
using namespace std;
int n,k,lim;
char dd[20];
string s;
bool dfs(int len){
	if(len>lim){
		int lef=0,mid=0;
//		for(int j=1;j<=lim;j++){
//			cout<<dd[j];
//		}
//		cout<<endl;
		for(int i=1;i<=lim;i++){
			bool eq=1;
			for(int j=0;i+j<=lim;j++){
				if(dd[i+j]>s[0+j] and eq==1){
					eq=0;
					break;
				}
				if(eq==0){
					lef++;
				}
				if(dd[i+j]<s[0+j]){
					eq=0;
					lef++;
				}
				if(j+1<n and eq==1){
					lef++;
				}
				if(eq==1 and j+1==n){
					mid++;
//					cout<<i<<" "<<j<<" "<<s<<endl;
				}
			}
		}
		if(lef==k and mid>0){
//			cout<<lef<<' '<<mid<<' '<<k<<" "<<lim<<endl;
			return 1;
		}
		return 0;
	}
	dd[len]='0';
	if(dfs(len+1)){
		return 1;
	}
	dd[len]='1';
	if(dfs(len+1)){
		return 1;
	}
	return 0;
}
bool dfs2(int len){
	if(len>lim){
		int lef=0,mid=0;
		int num=n-1;
		for(int i=1;i<=lim;i++){
			if(dd[i]=='0')
			{
				lef+=num;
			}
			else{
				num=0;
			}
			if(num<n-1){
				num++;
			}
		}
		if(lef==k){
//			cout<<lef<<' '<<mid<<' '<<k<<" "<<lim<<endl;
//			cout<<lef<<endl;
			return 1;
		}
		return 0;
	}
	dd[len]='0';
	if(dfs2(len+1)){
		return 1;
	}
	dd[len]='1';
	if(dfs2(len+1)){
		return 1;
	}
	return 0;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int ccc,T;
	cin>>ccc>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		bool zero=1;
		for(int i=0;i<n;i++){
			if(s[i]=='1'){
				zero=0;
				break;
			}
		}
		if(zero and n>=2){
			long long cnt=(2+n)*(n-1)/2;
			if(cnt>k){
				cout<<"Impossible"<<endl;
			}
			else{
				int num=1;
				while(k>cnt){
					if(k>=num){
						cout<<'0';
						k-=num;
					}
					if(num<n-1){
						num++;
					}
				}
//				n=1;
//cout<<k<<endl;
				for(int i=1;i<=15;i++){
					lim=i;
					if(dfs2(1)){
						for(int j=1;j<=lim;j++){
							cout<<dd[j];
						}
//						cout<<endl;
						break;
					}
				}
				cout<<endl;
			}
		}
		else if(n<=15){
			s+="00000000000000000000000";
			bool fail=1;
			for(int i=n;i<=15;i++){
				lim=i;
				if(dfs(1)){
					for(int j=1;j<=lim;j++){
						cout<<dd[j];
					}
					cout<<endl;
					fail=0;
					break;
				}
			}
			if(fail==1){
				cout<<"Impossible"<<endl;
			}
		}
		
	}
	return 0;
}
