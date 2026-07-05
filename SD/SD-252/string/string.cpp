#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
LL nums[210];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t_,n,k,fg0,fg1;
	string s,t;
	scanf("%d%d",&c,&t_);
	while(t_--){
		fg0=fg1=0;
		scanf("%d%d",&n,&k);
		cin>>s;
		for(int i=0;i<s.size();i++){
			fg0+=(s[i]=='0');
			fg1+=(s[i]=='1');
		}
		if(fg0==n&&(n>15||n==1)){
			if(n==1){
				puts("Impossible");
				continue;
			}
			int n2=k-n*(n+1)/2+1,n3;
			if(n2<0){
				puts("Impossible");
				continue;
			}
			t=s;
			while(n2>0){
				t=t+'0';
				n2-=n-1;
			}
			if(n2==0){
				cout<<t<<'\n';
				continue;
			}
			n2+=n-1;
			t.erase(0,1);
			for(int i=1;i<=200;i++){
				nums[i]=(i+max(i-n+2,1))*min(i,n-1)/2;
			}
			string t1,t2=t;
			for(int i=0;i<=n;i++){
				t1=t;
				n2+=i*(n-1);
				n3=n2;
				t1.erase(0,i);
				for(int j=n;n3>0;){
					while(nums[j]>n3)j--;
					n3-=nums[j];
					t1=t1+'1';
					for(int k=0;k<j;k++)t1=t1+'0';
				}
				if(t2.size()>t1.size()||i==0)t2=t1;
			}
			cout<<t2<<'\n';
		}else if(fg1==n&&n>15){//
			int n2=k-n*(n+1)/2+1,n3;
			if(n2<0){
				puts("Impossible");
				continue;
			}
			if(n2==0){
				cout<<s<<'\n';
				continue;
			}
			puts("Impossible");
		}else if(n<=15){
			string t1;
			int sum=0,fgfg=0,fg=0;
			for(int fgg=n;fgg<=15;fgg++){
				for(int aaa=0;aaa<(1<<(fgg));aaa++){
					sum=0;
					t1="";
					for(int nw=fgg-1;nw>=0;nw--){
						t1=t1+char(((aaa&(1<<nw))>>nw)+48);
					}
					int ss=t1.size();
					string t2;
					for(int i=1;i<ss;i++){
						for(int j=0;j+i-1<t1.size();j++){
							t2="";
							for(int k=j;k<=j+i-1;k++)t2=t2+t1[k];
							if(t2<s)sum++;
							else if(t2.size()==s.size()&&t2==s)fg=1;
//							if(aaa==5&&fgg==4)cout<<t2<<endl;
						}
					}
					if((sum==k)&&fg){
						cout<<t1<<'\n';
						fgfg=1;
						break;
					}
				}
				if(fgfg)break;
			}
			if(!fgfg)puts("Impossible");
		}else{
			puts("Impossible");
		}
	}
	return 0;
}
