#include<bits/stdc++.h>
using namespace std;
const int N=200+5;
#define endl '\n'
int c,t,n,k;
string s;
void solve1(){
	for(int i=1;i<=15;i++){
		for(int p=0;p<(1<<i);p++){
			string t="";
			for(int j=1;j<=i;j++)t+=((p>>(j-1))&1)+'0';
			bool flag=0;
			for(int j=0;j+n-1<i;j++){
				string tmp="";
				for(int k=j;k<=j+n-1;k++)tmp+=t[k];
				if(tmp==s){
					flag=1;
					break;
				}
			}
			if(!flag)continue;
			int cnt=0;
			for(int st=0;st<i;st++){
				string tmp="";
				for(int ed=st;ed<i;ed++){
					tmp+=t[ed];
					if(tmp<s)cnt++;
					else if(tmp>s)break;
				}
			}
			if(cnt==k){
				cout<<t<<endl;
				return;	
			}
		}
	}
	puts("Impossible");
}
string ans;int siz;
void dfs(int ssiz,int rest,string c,int x){
//	cout<<"rest="<<rest<<" "<<c<<endl;
	if(rest==0){
//		cout<<ans<<" "<<c<<" "<<c.size()+ssiz<<" "<<ans.size()+siz<<endl;
		if(ans=="2"){
			ans=c;
			siz=ssiz;
		}else if(c.size()+ssiz<ans.size()+siz){
			ans=c;
			siz=ssiz;
		}
		return;
	}
	if(x==0)return;
	for(int i=x;i>=1;i--){
		if(rest<(i*(i+1))/2)continue;
		rest-=(i*(i+1)/2);
		c+='1';for(int j=1;j<=i;j++)c+='0';
		dfs(ssiz,rest,c,i);
	}
}
void solve2(){
	if(n==1)puts("Impossible");
	int sum=(n-1)*(n-2)/2+2*(n-1);
	string t="";t=s;
	k-=sum;
//	printf("k=%d\n",k);
	if(k<0)puts("Impossible");
	else if(k==0)cout<<t<<endl;
	else{
		int m=k/(n-1),r=k%(n-1);
		ans="2";
		for(int p=0;p<=min(m,n-1);p++){
			int rest=p*(n-1)+r;
			dfs(m-p,rest,"",(sqrt(8*rest+1)-1)/2);
//			cout<<ans
		}
		cout<<t;
		for(int i=1;i<=siz;i++)cout<<'0';
		cout<<ans<<endl;
	}
}
void solve3(){
	int sum=n*(n-1)/2+n-1;
	if(k<sum){
		puts("Impossible");
		return;
	}
	for(int len=n;;len++){
//		printf("len=%d\n",len);
		int sum=len*(len+1)/2;
		if(sum<k)continue;
		int dis=sum-k;
		for(int num=1;num+n-1<=len;num++){
			int tmp=dis+(n-1)*num;
			if((tmp-num*(num-1)/2)%num!=0)continue;
			int pos=len-(tmp-(num-1)*num/2)/num-num+2;
//			printf("num=%d pos=%d\n",num,pos);
			if(pos+num+n-2<=len&&pos>0){
//				cout<<len<<endl<<s<<endl;
				for(int i=1;i<pos;i++)cout<<'0';
				for(int i=pos;i<=pos+num+n-2;i++)cout<<'1';
				for(int i=pos+num+n-1;i<=len;i++)cout<<'0';
				cout<<endl;
				return;
			}
		}
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(c<=3)solve1();
		else if(c>=4&&c<=6)solve2();
		else if(c>=7&&c<=9)solve3();
	}
	return 0;
} 