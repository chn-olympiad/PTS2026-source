#include<bits/stdc++.h>
using namespace std;
int a[2004],s1[2004],s2[2004],sl1,sl2,ans;
int dp1[2044],dp2[204],dp3[2044][2];
int ss1[2004],ss2[2004],ssl1,ssl2;
string a2,a3;
char a1;
int n,k,pd=0;
void get(){
	int wz,pd1=0;
	for(int i=1;i<=n;i++){
		wz=1;pd1=0;
		for(int j=i;j<=n;j++){
			if(a[j]<a[wz])pd1=1;
			if(pd1||(a[j]==a[wz]&&j-i+1!=n))wz++;
			else break;
			k--;
		}
	}
	return;
}
int get1(){
	int res=0;
	a3="";
	for(int i=ssl1;i>=1;i--){
		if(ss1[i]==0)a3+="0";
		else a3+="1";
		if(a3<a2)res++;
	}
	for(int i=1;i<=n;i++){
		if(a[i]==0)a3+="0";
		else a3+="1";
		if(a3<a2)res++;
	}
	for(int i=1;i<=ssl2;i++){
		if(ss2[i]==0)a3+="0";
		else a3+="1";
		if(a3<a2)res++;
	}
	return res;
}
int get2(){
	int res=0;
	a3="";
	for(int i=ssl2;i>=1;i--){
		if(ss2[i]==0)a3="0"+a3;
		else a3="1"+a3;
		if(a3<a2)res++;
	}
	for(int i=n;i>=1;i--){
		if(a[i]==0)a3="0"+a3;
		else a3="1"+a3;
		if(a3<a2)res++;
	}
	for(int i=1;i<=ssl1;i++){
		if(ss1[i]==0)a3="0"+a3;
		else a3="1"+a3;
		if(a3<a2)res++;
	}
	return res;
}
void dfs(int cd,int kk,int dd){
	if(cd>=ans||kk>k)return;
	if(kk==k){
		if(cd<ans){
			ans=cd;pd=1;
			sl1=ssl1;sl2=ssl2;
			for(int i=1;i<=sl1;i++)s1[i]=ss1[i];
			for(int i=1;i<=sl2;i++)s2[i]=ss2[i];
		}
		return;
	}
	int k1;
	if(dd==0){
		ssl1++;ss1[ssl1]=0;
		k1=get1();
		dfs(cd+1,kk+k1,0);
		ssl1--;
		ssl1++;ss1[ssl1]=1;
		k1=get1();
		dfs(cd+1,kk+k1,0);
		ssl1--;
	}
	ssl2++;ss2[ssl2]=0;
	k1=get2();
	dfs(cd+1,kk+k1,1);
	ssl2--;
	ssl2++;ss2[ssl2]=1;
	k1=get2();
	dfs(cd+1,kk+k1,1);
	ssl2--;
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		sl1=0,sl2=0,ans=1000044;
		cin>>n>>k;
		pd=0;
		for(int i=1;i<=n;i++){
			cin>>a1;
			a[i]=a1-'0';
		}
		get();
		if(c>=1&&c<=3){
			a2="";
			for(int i=1;i<=n;i++){
				if(a[i]==0)a2+="0";
				else a2+="1";
			}
			ans=16;
			dfs(n,0,0);
		}
		if(c>=4&&c<=6){
			memset(dp1,0x3f,sizeof dp1);
			dp1[0]=0;
			for(int i=1;i<n;i++){
				dp2[i]=dp2[i-1]+i;
			}
			for(int i=2;i<=2000;i++){
				for(int j=1;j<n;j++){
					if(dp2[j]<=i&&dp1[i]>dp1[i-dp2[j]]+j+1){
						dp1[i]=dp1[i-dp2[j]]+j+1;
						dp3[i][0]=i-dp2[j];dp3[i][1]=j;
					}
				}
			}
			int kk=0,sl=0;
			while(k>=0){
				if(ans>=n+sl+dp1[k]){
					ans=n+sl+dp1[k];kk=k;
					pd=1;sl1=sl;
				}
				k-=n-1;
				sl++;
			}
			while(kk){
				sl2++;s2[sl2]=1;
				for(int i=1;i<=dp3[kk][1];i++){
					sl2++;s2[sl2]=0;
				}
				kk=dp3[kk][0];
			}
			for(int i=sl1;i>=1;i--){
				s1[i]=0;
			}
		}
		if(c>=7&&c<=9){
			;
		}
		if(pd){
			for(int i=sl1;i>=1;i--){
				cout<<s1[i];
			}
			for(int i=1;i<=n;i++){
				cout<<a[i];
			}
			for(int i=1;i<=sl2;i++){
				cout<<s2[i];
			}
			cout<<"\n";
		}
		else{
			cout<<"Impossible\n";
		}
	}
	return 0;
}
