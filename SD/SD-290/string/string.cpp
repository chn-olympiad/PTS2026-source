#include<bits/stdc++.h>
using namespace std;
int c,t;
int n,k;
string s;
int num[20];
int tot;
/*bool pd(int l){
	for(int i=l,j=0;i>=l-n+1;i--,j++){
		if(num[i]>=(s[j]-'0')) return 0;
	}
	return 1;
}
bool CK(int l){
	for(int i=l,j=0;i>=l-n+1;i--,j++){
		if(num[i]!=(s[j]-'0')){
	//		cout<<"n s "<<i<<" "<<j<<" "<<num[i]<<" "<<s[j]<<"\n";
			return 0;
		} 
	}
	return 1;
}
bool ck(){
	int s=0;
	for(int i=1;i<n;i++) s+=tot-i+1;
	bool f=0;
	for(int i=tot;i>=n;i--){
		if(pd(i)) s++;
		if(CK(i)) f=1;
	}
	//cout<<s<<" "<<f<<"\n";
	return (s==k)&&f;
}
bool check(int x){
//	cout<<x<<"\n";
	int y=x;
	tot=0;
	while(y){
		if(y&1) num[++tot]=1;
		else num[++tot]=0;
		y>>=1;
	}	
	for(int i=)
	//cout<<"tot "<<tot<<"\n";
	return ck();
}
bool check2(int x){
	tot=x;
//	cout<<"x "<<x<<"\n";
	for(int i=1;i<=x;i++) num[i]=0;
	//cout<<"tot "<<tot<<"\n";
	return ck();
} */
int len,mn;
int get(int x){
	int s=1,t=1;
	while(x){
		if(x>=t){
			x-=t;
			s++;
			t++;
			if(t>=n) {
				s++,t=1;
			}
		}
		else{
			s++,t=1;
		}
	}
	return s;
}
signed main(){
	freopen("string.in","r",stdin);
 	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
	//	cout<<"T\n";
		scanf("%d%d",&n,&k);
		cin>>s;
		for(int i=n;i>=2;i--) k-=i;
	//	cout<<k<<"\n";
		if(k<0) {
			cout<<"Impossible\n";
			continue;
		}
		len=n,mn=len+get(k);
		int id=len,pq,t=1;
		while(k>=n-1){
			k-=(n-1);
			len++;
		//	cout<<"k"<<k<<" "<<get(k)<<"\n";
			if(mn>get(k)+len) id=len,pq=k,mn=get(k)+len;
			//s=s+'0';
		}
		//cout<<k<<"\n";
		if(!k){
			for(int i=1;i<=len;i++){
				printf("0");
			}
			printf("\n");
			continue;
		}
		for(int i=1;i<=id;i++) printf("0");
		printf("1");
		while(pq){
			if(pq>=t){
				pq-=t;
				printf("0");
				t++;
			}
			else {
				printf("1");
				t=1;
			}
		}
		printf("\n");
	}
}
