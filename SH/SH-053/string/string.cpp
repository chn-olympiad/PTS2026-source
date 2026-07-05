#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;
char user;
void file(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
}
void input(){
	cin>>n>>k>>s;
}
namespace sub1_3{
	bool check(string t){
		int tot=0,tlen=t.length();
		for(int i=0;i<tlen;i++){
			bool flag=false;
			for(int j=0;i+j<tlen and j<n;j++){
				if(flag)tot++;
				else if(t[i+j]==s[j] and s[j+1]!='\0')tot++;
				else if(t[i+j]<s[j])tot++,flag=true;
				else if(t[i+j]>s[j])break;
			}
			if(flag)tot+=max(0,tlen-i-n);
			//cout<<tot<<endl;
		}
		//cout<<t<<" "<<tot<<endl;
		if(tot==k)return true;
		else return false;
	}
	void func(){
		for(int len=1;len+n<=15;len++){
			for(int pr=0;pr<=len;pr++){
				int bhd=len-pr;
				for(int pstat=0;pstat<(1<<pr);pstat++){
					for(int bstat=0;bstat<(1<<bhd);bstat++){
						string t="";
						for(int i=0;i<pr;i++){
							t+=((pstat>>i)&1)+'0';
						}
						t+=s;
						for(int i=0;i<bhd;i++){
							t+=((bstat>>i)&1)+'0';
						}
						if(check(t)){
							cout<<t<<endl;
							return;
						}
					}
				}
			}
		}
		cout<<"Impossible"<<endl;
	}

}
namespace sub7_9{
	void func(){
		int len=sqrt(2*k)-2;
		for(;len*(len+1)<2*k;len++);
		int delta=(len+1)*len/2-k;
		//printf("%d\n",delta);
		for(int intv=1;intv<=len;intv++){
			if((2*delta+intv-intv*intv)%(2*intv)){
				//printf("HELLO");
				int a=(2*delta+intv-intv*intv)/(2*intv);
				int st=len-a-n-intv+3;
				if(a<=0 or st<=0)continue;
				for(int i=1;i<st;i++)printf("0");
				for(int i=st;i<=len-a+1;i++)printf("1");
				for(int i=len-a+2;i<=len;i++)printf("0");
				printf("\n");
				return;
			}
		}
		cout<<"Impossible"<<endl;
	}
}
int main(){
	file();
	cin>>c>>t;
	while(t--){
		input();
		if(c>=1 and c<=3)sub1_3::func();
		if(c>=7 and c<=9)sub7_9::func();
	}
}
